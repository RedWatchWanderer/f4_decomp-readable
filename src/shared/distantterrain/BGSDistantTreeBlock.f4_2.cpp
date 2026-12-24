// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x1407afb00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDistantTreeBlock_AddTree {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// The distant tree type table (meaning reasoned from the bounds test: an entry count and a data pointer).
extern unsigned int BGSDistantTreeBlock_TreeTypes_iSize;
extern void* BGSDistantTreeBlock_spAtlasTexture;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    T& operator[](unsigned int uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != -1)
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        return uiIndex;
    }

    void SetAllocSize(unsigned int auiCount)
    {
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
    }
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);
    entry_type* GetFreeEntry(entry_type* apTable);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};


template <class Traits>
template <class PreviousValueFunctor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
                                          const typename Traits::value_type& aValue, PreviousValueFunctor&)
{
    if (!apTable)
        return false;
    entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
    if (!pEntry->pNext) {
        pEntry->key = aKey;
        pEntry->pNext = pTerminator;
        pEntry->value = aValue;
        --uiFree;
        return true;
    }
    entry_type* pSearch = pEntry;
    do {
        if (pSearch->key == aKey) {
            pSearch->value = aValue;
            return true;
        }
        pSearch = pSearch->pNext;
    } while (pSearch != pTerminator);
    entry_type* pFree = GetFreeEntry(apTable);
    if (!pFree)
        return false;
    entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
    if (pEntry == pHome) {
        pFree->key = aKey;
        pFree->pNext = pEntry->pNext;
        pFree->value = aValue;
        pEntry->pNext = pFree;
    } else {
        entry_type* pPrevious = pHome;
        while (pPrevious->pNext != pEntry)
            pPrevious = pPrevious->pNext;
        *pFree = *pEntry;
        pPrevious->pNext = pFree;
        pEntry->key = aKey;
        pEntry->pNext = pTerminator;
        pEntry->value = aValue;
    }
    return true;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const unsigned int uiHash = (*this)(aKey);
        typename Traits::entry_type* pEntry = this->GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
    __forceinline bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};

class BGSTerrainNode;
class BSMultiStreamInstanceTriShape;

// a counted pointer to a ref-counted object; its default constructor clears it
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (class BGSDistantTreeBlock, 136 bytes)
class BGSDistantTreeBlock
{
public:
    struct InstanceData
    {
        unsigned int id;
        unsigned short x;
        unsigned short y;
        unsigned short z;
        unsigned short fRotZ;
        unsigned short fScale;
        bool bHidden;
    };

    // 40 bytes; its constructor is compiler-generated src: PC_PDB_2019
    struct TreeGroup
    {
        TreeGroup() {}

        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> Instances;
        unsigned int uiNum;
        bool bShaderPropertyUpToDate;
        unsigned char ucTreeType;
    };

    void AddTree(unsigned int uiType, InstanceData const& apInstanceData);

    BSTArray<TreeGroup*, BSTArrayHeapAllocator> TreeGroups;
    BSTHashMap<unsigned int, InstanceData*, BSTDefaultScatterTable> InstanceMap;
    BSTHashMap<unsigned int, TreeGroup*, BSTDefaultScatterTable> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;
};

template <>
unsigned int BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>::Add(
    const BGSDistantTreeBlock::InstanceData& aItem);

// src: PC_PDB_2019 0x1407afb00
void BGSDistantTreeBlock::AddTree(unsigned int uiType, InstanceData const& apInstanceData)
{
    if (uiType < BGSDistantTreeBlock_TreeTypes_iSize && BGSDistantTreeBlock_spAtlasTexture)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(83), false, 0, 0);
        TreeGroup* pgroup;
        if (!NextGroup.GetAt(uiType, pgroup) || !pgroup || pgroup->Instances.size == 75)
        {
            pgroup = new TreeGroup;
            pgroup->ucTreeType = static_cast<unsigned char>(uiType);
            TreeGroups.Add(pgroup);
            NextGroup.SetAt(uiType, pgroup);
            pgroup->uiNum = TreeGroups.size - 1;
            pgroup->Instances.SetAllocSize(75);
            pgroup->bShaderPropertyUpToDate = false;
        }
        pgroup->Instances.Add(apInstanceData);
        InstanceData* pinst = &pgroup->Instances[pgroup->Instances.size - 1];
        pinst->bHidden = false;
        InstanceMap.SetAt(pinst->id, pinst);
    }
}
}   // namespace ns_BGSDistantTreeBlock_AddTree
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407b0670
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDistantTreeBlock_ReadTypes {
// src: PC_PDB_2019 0x1407b0670
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    unsigned int previous;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    // Q14: the game stores the pointer both before and after taking the reference
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        Assign(arOther.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& back() { return static_cast<T*>(this->data)[size - 1]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            new (pItem) T(arItem);
        }
        return uiIndex;
    }

    void clear()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual size_t DoRead(void* apBuffer, size_t auiBytes);

    size_t Read(void* apBuffer, size_t auiBytes)
    {
        size_t uiRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class BGSDistantTreeBlock {
public:
    struct TreeType {
        unsigned int unk00;
        float unk04;
        float unk08;
        float unk0C;
        float unk10;
        float unk14;
        float unk18;
        NiPointer<NiRefObject> spUnk20;
    };

    static void ReadTypes(NiBinaryStream& arInputFile);
    static void AddType(const TreeType& arType);

private:
    static void AllocateStaticDataForTreeType(TreeType& arType);
};

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;

inline void BGSDistantTreeBlock::AddType(const TreeType& arType)
{
    AutoMemContext kContext(0x53);
    BGSDistantTreeBlock_TreeTypes.Add(arType);
    AllocateStaticDataForTreeType(BGSDistantTreeBlock_TreeTypes.back());
}

void BGSDistantTreeBlock::ReadTypes(NiBinaryStream& arInputFile)
{
    AutoMemContext kContext(0x53);
    BGSDistantTreeBlock_TreeTypes.clear();

    unsigned int uiNumTypes = 0;
    arInputFile.Read(&uiNumTypes, sizeof(uiNumTypes));
    for (unsigned int i = 0; i < uiNumTypes; ++i) {
        TreeType kNewType;
        arInputFile.Read(&kNewType.unk00, sizeof(kNewType.unk00));
        arInputFile.Read(&kNewType.unk04, sizeof(float));
        arInputFile.Read(&kNewType.unk08, sizeof(float));
        arInputFile.Read(&kNewType.unk0C, sizeof(float));
        arInputFile.Read(&kNewType.unk10, sizeof(float));
        arInputFile.Read(&kNewType.unk14, sizeof(float));
        arInputFile.Read(&kNewType.unk18, sizeof(float));
        arInputFile.Read(&kNewType.spUnk20, sizeof(kNewType.spUnk20));
        // Q14: the pointer value stored in the file is meaningless; the bytes are zeroed, then the pointer reset
        memset(&kNewType.spUnk20, 0, sizeof(kNewType.spUnk20));
        kNewType.spUnk20 = 0;
        AddType(kNewType);
    }
}
}   // namespace ns_BGSDistantTreeBlock_ReadTypes
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
