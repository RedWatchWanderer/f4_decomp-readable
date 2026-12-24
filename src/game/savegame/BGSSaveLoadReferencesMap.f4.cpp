// Functions of game/savegame/BGSSaveLoadReferencesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x140cfcd00
namespace ns_BGSSaveLoadReferencesMap_dtor {
struct BSTScatterTableDefaultKVStorage
{
};

template <class T>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class KVStorage>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class KVStorage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

public:
    unsigned char m_data[40];               // +0x00
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Traits>
class BSTHashMap
{
public:
    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<Traits> m_table;        // +0x08
};

class BGSCellNumericIDArrayMap;

template <class T, class Allocator>
class BSTArray;

typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> UIntUIntTraits;

typedef BSTScatterTableTraits<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage> >,
    8> UIntCellTraits;

typedef BSTScatterTableTraits<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8> UIntArrayTraits;

class BGSCellNumericIDArrayMap
{
public:
    void Clear();                           // 0x140cfc910
    ~BGSCellNumericIDArrayMap() { Clear(); }

    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<UIntArrayTraits> m_table; // +0x08
};

class BGSSaveLoadReferencesMap
{
public:
    void Clear();                           // 0x140cfcd50
    ~BGSSaveLoadReferencesMap();

    BSTHashMap<UIntUIntTraits> MovedReferencesMap;              // +0x00
    BGSCellNumericIDArrayMap InteriorReferencesMap;             // +0x30
    BSTHashMap<UIntCellTraits> WorldspaceReferencesMap;         // +0x60
    BSSpinLock Lock;                                            // +0x90
};

// src: PC_PDB_2019 0x140cfcd00
BGSSaveLoadReferencesMap::~BGSSaveLoadReferencesMap()
{
    Clear();
}
}   // namespace ns_BGSSaveLoadReferencesMap_dtor

// @f4 0x140cfd030
namespace ns_BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int_NiPoint3 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_data, uint32_t a_seed);
}

class TESWorldSpace {
public:
    static int32_t GetKeyForWorldCoord(const NiPoint3& a_coord);
};

class BGSCellNumericIDArrayMap {
public:
    void RemoveReference(uint32_t a_key, uint32_t a_refId);
};

struct CellMapEntry {
    uint32_t key;
    uint32_t pad04;
    BGSCellNumericIDArrayMap* value;
    CellMapEntry* next;
};

struct CellMapTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t m_size;
    uint64_t unk10;
    CellMapEntry* m_sentinel;
    uint64_t unk20;
    CellMapEntry* m_entries;

    bool Find(uint32_t a_key, BGSCellNumericIDArrayMap*& a_out) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, a_key, 0);
        CellMapEntry* entries = m_entries;
        CellMapEntry* found = 0;
        if (entries) {
            CellMapEntry* entry = &entries[hash & (m_size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            a_out = found->value;
        }
        return ok;
    }
};

class Target {
public:
    uint64_t unk00[12];
    CellMapTable m_table;
    BSSpinLock m_lock;

    void Remove(uint32_t a_key, uint32_t a_refId, const NiPoint3& a_coord);
};

void Target::Remove(uint32_t a_key, uint32_t a_refId, const NiPoint3& a_coord) {
    LockGuard guard(&m_lock);
    BGSCellNumericIDArrayMap* map;
    if (m_table.Find(a_key, map)) {
        map->RemoveReference(TESWorldSpace::GetKeyForWorldCoord(a_coord), a_refId);
    }
}
}   // namespace ns_BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int_NiPoint3

// @f4 0x140cfd120
namespace ns_BGSSaveLoadReferencesMap_LoadReferencesForCell {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

// The allocator part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

// The count part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool RemoveAt(Entry* apTable, unsigned int aHashValue, const Key& aKey, Value& arValue)
    {
        if (!apTable)
            return false;
        Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (!entry->pNext)
            return false;
        Entry* prev = 0;
        do {
            if (entry->key == aKey) {
                Entry* next = entry->pNext;
                arValue = entry->value;
                if (next == pTerminator) {
                    if (prev)
                        prev->pNext = pTerminator;
                    entry->pNext = 0;
                } else {
                    entry->pNext = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->pNext = 0;
                }
                ++uiFree;
                return true;
            }
            prev = entry;
            entry = entry->pNext;
        } while (entry != pTerminator);
        return false;
    }

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
    static void CalculateHashOut(unsigned int& arHash, const Key& aKey)
    {
        BSCRC32::GenerateCRC(arHash, aKey, 0);
    }
    __forceinline bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline bool RemoveAt(const Key& aKey, Value& arValue)
    {
        unsigned int hash = CalculateHash(aKey);
        return Kernel::RemoveAt(this->pTable, hash, aKey, arValue);
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BGSCellNumericIDArrayMap : public BSTHashMap<uint32_t, BSTArray<uint32_t>*> {
};

class TESForm {
public:
    void* vtable;          // 00
    void* pSourceFiles;    // 08
    uint32_t iFormFlags;   // 10
    uint32_t iFormID;      // 14
    char pad18[0x18];      // 18
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsCellFlag13() const { return (iFormFlags >> 13) & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char pad30[0x10];               // 30
    uint16_t sCellFlags;            // 40
    char pad42[0x86];               // 42
    TESWorldSpace* pWorldSpace;     // c8
};

class BGSReconstructFormsInAllFilesMap;

class BGSSaveLoadReferencesMap {
public:
    void LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms);
    void LoadChangedReference(uint32_t auiFormID, BGSReconstructFormsInAllFilesMap* apReconstructForms);

    static uint32_t MakeCellID(int aiX, int aiY) { return (uint32_t)(aiX << 16) | (uint16_t)aiY; }

    BSTHashMap<uint32_t, uint32_t> MovedReferencesMap;                           // 00
    BGSCellNumericIDArrayMap InteriorReferencesMap;                             // 30
    BSTHashMap<uint32_t, BGSCellNumericIDArrayMap*> WorldspaceReferencesMap;    // 60
    uint64_t Lock;                                                              // 90
};

// src: PC_PDB_2019 0x140cfd120
void BGSSaveLoadReferencesMap::LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms)
{
    BGSCellNumericIDArrayMap* pMap = 0;
    uint32_t uiID;
    if (apCell->IsInterior() || apCell->IsCellFlag13()) {
        uiID = apCell->iFormID;
        pMap = &InteriorReferencesMap;
    } else {
        uiID = MakeCellID((int16_t)apCell->GetDataX(), (int16_t)apCell->GetDataY());
        uint32_t uiWorldSpaceID = apCell->GetWorldSpace()->iFormID;
        WorldspaceReferencesMap.GetAt(uiWorldSpaceID, pMap);
    }
    if (pMap) {
        BSTArray<uint32_t>* pArray = 0;
        if (pMap->RemoveAt(uiID, pArray) && pArray) {
            for (uint32_t i = 0; i < pArray->size; ++i)
                LoadChangedReference((*pArray)[i], apReconstructForms);
            delete pArray;
        }
    }
}
}   // namespace ns_BGSSaveLoadReferencesMap_LoadReferencesForCell
