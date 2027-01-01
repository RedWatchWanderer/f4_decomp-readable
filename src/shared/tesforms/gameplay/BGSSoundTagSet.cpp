// Functions of shared/tesforms/gameplay/BGSSoundTagSet in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "NiPoint3.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/MapEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScrapBuffer.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/FixedStr.h"
#include "shared/FixedString.h"
#include "MemoryManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/OBJECT_TYPE.h"
#include "layout/BSTScatterTableKernel_BSFixedString_BGSSoundDescriptorForm.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x1402deb70  shared/tesforms/gameplay/BGSSoundTagSet.cpp:26
namespace ns_BGSSoundTagSet_ctor {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;

#pragma pack(push, 1)
// Stand-in for the base class; its constructor is TESForm_ctor.
class BGSSoundTagBase_TESForm_ctor
{
public:
    BGSSoundTagBase_TESForm_ctor() throw();
    virtual ~BGSSoundTagBase_TESForm_ctor();

    char pad08[0x1a - 0x8];
    uint8_t flags;              // 0x1a
    char pad1b[0x2c - 0x1b];
};

struct SoundTagData
{
    uint64_t field2c;           // 0x2c
    uint32_t field34;           // 0x34
    void* field38;              // 0x38
    char pad40[8];
    uint64_t field48;           // 0x48

    SoundTagData() throw() : field2c(0), field34(0), field38(&BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm), field48(0) {}
};

// src: RTTI (class name)
class BGSSoundTagSet : public BGSSoundTagBase_TESForm_ctor
{
public:
    BGSSoundTagSet() throw();
    virtual ~BGSSoundTagSet();

    SoundTagData data;
};
#pragma pack(pop)

BGSSoundTagSet::BGSSoundTagSet() throw()
{
    flags = 0x99;
}
}   // namespace ns_BGSSoundTagSet_ctor

// @f4 0x1402debc0  shared/tesforms/gameplay/BGSSoundTagSet.cpp:32
namespace ns_BGSSoundTagSet_dtor {
extern const void* const BGSSoundTagSet_vftable[];
extern void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(void*);
extern void TESForm_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundTagSet(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = BGSSoundTagSet_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(object + 0x28);
    TESForm_dtor(object);
}
}   // namespace ns_BGSSoundTagSet_dtor

// @f4 0x1402debf0  shared/tesforms/gameplay/BGSSoundTagSet.cpp:134
namespace ns_BGSSoundTagSet_LookupTag {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pNext; };

struct BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ptr {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x28];
    BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arTag)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* e = table->table.find(arTag);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BGSSoundTagSet_LookupTag

// @f4 0x1402dec80  shared/tesforms/gameplay/BGSSoundTagSet.cpp:72
namespace ns_BGSSoundTagSet_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_currentform_sFormVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_actualChunkSize;   // 2b8
};

namespace BGSMod {
namespace Template {
class Items
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};
}
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString* BSFixedString_ctor();                               // constructor (empty)
    BSFixedString* BSFixedString_ctor_2(const BSFixedString& arOther);   // copy constructor
    void BSFixedString_dtor();                                         // destructor
    BSFixedString& BSFixedString_operator_shl(const char* apString);           // operator=(const char*)

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>)
struct BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr
{
    BSFixedString Key;                  // 00
    BGSSoundDescriptorForm* Value;      // 08
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pNext;                // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ptr
{
    void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* GetFreeEntry(BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* apEntries)
    {
        BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* free = 0;
        const uint32_t freeCount = uiFree;
        if (freeCount) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* candidate = &apEntries[uiLastFree];
                if (!candidate->pNext)
                    free = candidate;
            } while (!free);
            uiFree = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BSFixedString& arKey, BGSSoundDescriptorForm* apValue)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* entries = pTable;
            if (entries) {
                const uint32_t mask = uiSize - 1;
                BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* entry = &entries[hash & mask];
                if (!entry->pNext) {
                    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* sentinel = pTerminator;
                    entry->Key.BSFixedString_ctor_2(arKey);
                    entry->Value = apValue;
                    entry->pNext = sentinel;
                    --uiFree;
                    return;
                }
                BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* iter = entry;
                do {
                    if (iter->Key.m_data == arKey.m_data) {
                        iter->Value = apValue;
                        return;
                    }
                    iter = iter->pNext;
                } while (iter != pTerminator);
                BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* free = GetFreeEntry(entries);
                if (free) {
                    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* home = &entries[CalcHash(entry->Key) & (uiSize - 1)];
                    if (entry == home) {
                        BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* next = entry->pNext;
                        free->Key.BSFixedString_ctor_2(arKey);
                        free->Value = apValue;
                        free->pNext = next;
                        entry->pNext = free;
                    } else {
                        BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* prev = home;
                        while (prev->pNext != entry)
                            prev = prev->pNext;
                        memcpy_s(free, sizeof(BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr), entry, sizeof(BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr));
                        prev->pNext = free;
                        BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* sentinel = pTerminator;
                        entry->Key.BSFixedString_ctor_2(arKey);
                        entry->Value = apValue;
                        entry->pNext = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm();
        }
    }

    uint8_t pad00[0x04];
    uint32_t uiSize;            // 04
    uint32_t uiFree;           // 08
    uint32_t uiLastFree;           // 0c
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pTerminator;      // 10
    uint8_t pad18[0x20 - 0x18];
    BSTScatterTableEntry_BSFixedString_BGSSoundDescriptorForm_ptr* pTable;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
struct SoundTagMap
{
    uint8_t pad00[0x08];
    BSTDefaultScatterTable_BSFixedString_BGSSoundDescriptorForm_ptr m_table;          // 08
};

// One TNAM chunk: the descriptor's form ID followed by the tag string.  src: reasoned name
struct BGSSoundTagSet_TagMapTESFileHelper
{
    BSFixedString sTag;              // 00
    uint32_t uiDescriptorFormID;    // 08
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 (BGSSoundTagSet::Load)
bool BGSSoundTagSet::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_actualChunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_TNAM: {
            BGSSoundTagSet_TagMapTESFileHelper helper;
            helper.sTag.BSFixedString_ctor();
            const uint32_t size = apFile->m_actualChunkSize;
            helper.uiDescriptorFormID = 0;
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(size, 8);
            char* data = buffer.m_data;
            apFile->GetChunkData(data, size);
            memcpy_s(&helper.uiDescriptorFormID, sizeof(helper.uiDescriptorFormID), data, sizeof(helper.uiDescriptorFormID));
            helper.sTag.BSFixedString_operator_shl(data + 4);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            SoundTags.m_table.Insert(helper.sTag, (BGSSoundDescriptorForm*)(uintptr_t)helper.uiDescriptorFormID);
            helper.sTag.BSFixedString_dtor();
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSMod::Template::Items* ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSSoundTagSet_Load

// @f4 0x1402df060  shared/tesforms/gameplay/BGSSoundTagSet.cpp:105
namespace ns_BGSSoundTagSet_InitItemImpl {
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    void SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x20 - 0x14];
};


namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t auiFormID);
}

// Exchanges two values.  src: reasoned name
template <class T>
inline void BSTSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    // Exchanges the contents (allocator excluded) with another table.  src: reasoned name
    void swap(BSTScatterTableBase& arOther)
    {
        BSTSwap(m_capacity, arOther.m_capacity);
        BSTSwap(m_freeCount, arOther.m_freeCount);
        BSTSwap(m_freeIndex, arOther.m_freeIndex);
        BSTSwap(m_sentinel, arOther.m_sentinel);
        BSTSwap(m_entries, arOther.m_entries);
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const BSTScatterTableBase& arTable) : m_entry(0), m_end(0)
        {
            if (arTable.m_entries) {
                m_entry = arTable.m_entries;
                m_end = arTable.m_entries + arTable.m_capacity;
            }
            while (arTable.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(Entry* apEntry, Entry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        Entry* operator->() const { return m_entry; }

        Entry* m_entry;
        Entry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        Entry* pend;
        if (m_entries)
            pend = m_entries + m_capacity;
        else
            pend = 0;
        return iterator(pend, pend);
    }

    // src: symbol map (the constructor and destructor as placeholders: the function has no handler)
    void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(uint32_t auiCount);     // BSTScatterTableBase(uint32_t)
    void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm();                      // ~BSTScatterTableBase()

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:

    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SoundTagTraits;

// src: PC_PDB_2019 (the 8 bytes in front of the scatter table)
struct BSTHashMapHeader
{
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
class SoundTagMap : public BSTHashMapHeader, public BSTScatterTable<SoundTagTraits>
{
public:
    typedef BSTScatterTable<SoundTagTraits> Table;

    void swap(SoundTagMap& arOther)
    {
        Table* pthis = this;
        Table* pother = &arOther;
        pthis->Table::swap(*pother);
    }
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual void InitItemImpl();

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 0x1402df060
void BGSSoundTagSet::InitItemImpl()
{
    if (!IsInitialized()) {
        uint32_t uitempID = 0;
        SoundTagMap initMap;
        initMap.BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(SoundTags.size());
        for (SoundTagMap::iterator it = SoundTags.begin(), itEnd = SoundTags.end(); it != itEnd; ++it) {
            BGSSoundDescriptorForm* pdescriptor = it->value;
            uitempID = (uint32_t)(uintptr_t)pdescriptor;
            if (uitempID) {
                AddCompileIndex(uitempID, GetFile(-1));
                pdescriptor = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pdescriptor)
                    continue;
            }
            initMap.SetAt(it->key, pdescriptor);
        }
        SoundTags.swap(initMap);
        SetInitialized(true);
        initMap.BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm();
    }
}
}   // namespace ns_BGSSoundTagSet_InitItemImpl

// @f4 0x1402df260  shared/tesforms/gameplay/BGSSoundTagSet.cpp:126
namespace ns_BGSSoundTagSet_ClearData {
// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct BGSSoundTagSet
{
    uint64_t unk00;                 // 0x00
    uint64_t SourceFiles;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap table;        // 0x28
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(MapEntry* entry, uint64_t* value);
void BSFixedString_dtor(MapEntry* entry);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BGSSoundTagSet_ClearData(BGSSoundTagSet* owner)
{
    MapEntry* entry = owner->table.buckets;
    if (entry != 0) {
        for (uint32_t remaining = owner->table.count; remaining-- != 0;) {
            if (entry->next != 0) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSoundDescriptorForm(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = owner->table.buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace ns_BGSSoundTagSet_ClearData

// @f4 0x1402df330  shared/tesforms/gameplay/BGSSoundTagSet.cpp:40
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct LocalBSFixedString {
    void* data;
    uint32_t unk08;
};


extern "C" LocalBSFixedString* BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString(LocalBSFixedString* self, const LocalBSFixedString* asTag, BGSSoundDescriptorForm* apDescriptor)
{
    BSFixedString_ctor_2(self, asTag);
    if (apDescriptor != nullptr) {
        self->unk08 = apDescriptor->iFormID;
    } else {
        self->unk08 = 0;
    }
    return self;
}
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_ctor_BSFixedString

// @f4 0x1402df380  shared/tesforms/gameplay/BGSSoundTagSet.cpp:45
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_Load {
// src: reasoned name unknown; kept as the placeholder.

struct ScrapBuffer
{
    uint8_t* pPtr;
};

struct TESFile
{
    uint8_t unk00[0x2b8];
    uint32_t m_actualChunkSize;
};

struct TagMapTESFileHelper
{
    void* sTag;
    uint32_t uiDescriptorFormID;
    void Load(TESFile& source);
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void TESFile_GetChunkData_uint(TESFile* source, uint8_t* out, uint32_t size);
void BSFixedString_operator_shl(TagMapTESFileHelper* target, const uint8_t* data);

// Serializes the source into a temporary buffer, copies its leading 32-bit
// header into the target and hands the remaining bytes to the target loader.
void TagMapTESFileHelper::Load(TESFile& arFile)
{
    uint32_t uichunkSize = arFile.m_actualChunkSize;
    ScrapBuffer buf;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buf, uichunkSize, 8);
    uint8_t* pbuf = buf.pPtr;
    TESFile_GetChunkData_uint(&arFile, pbuf, uichunkSize);
    memcpy_s(&uiDescriptorFormID, 4, pbuf, 4);
    BSFixedString_operator_shl(this, pbuf + 4);
    MemoryManager_AutoScrapBuffer_dtor(&buf);
}
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_Load

// @f4 0x1402df430  shared/tesforms/gameplay/BGSSoundTagSet.cpp:111
namespace ns_BGSSoundTagSet_lambda_41efea92_operator_call {
class TESFile;

class TESForm {
public:
    TESFile* GetFile(int32_t idx);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

namespace BGSAudio {
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint64_t value, uint32_t seed);
}

struct BSFixedString {
    uint64_t pData;
};


struct SoundTagTable {
    uint8_t pad00[0x20];
    void* pTable;
};

struct BGSSoundTagSet {
    uint8_t pad00[0x08];
    SoundTagTable table;
};

extern bool BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(SoundTagTable* table, void* entries, uint32_t hash, const BSFixedString& asTag,
                          BGSSoundDescriptorForm* const& apDescriptor, NoOpPreviousValueFunctor& prev);
extern void BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(SoundTagTable* table);

static inline uint32_t CalcTagHash(const BSFixedString& asTag) {
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, asTag.pData, 0);
    return hash;
}

struct SoundTagResolveFunctor {
    uint32_t* uitempID;
    TESForm* __this;
    BGSSoundTagSet* pTagSet;

    // src: PC_PDB_2019 0x1402df430
    uint32_t operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const;
};

// src: PC_PDB_2019 0x1402df430
uint32_t SoundTagResolveFunctor::operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const {
    TESForm* form = __this;
    uint32_t* formIDPtr = uitempID;
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apDescriptor));
    *formIDPtr = formID;
    if (formID != 0 && form != nullptr) {
        TESFile* file = form->GetFile(-1);
        TESForm::AddCompileIndex(*formIDPtr, file);
        apDescriptor = BGSAudio::GetSoundDescriptor(*formIDPtr);
        if (apDescriptor == nullptr) {
            return 1;
        }
    }

    SoundTagTable* table = &pTagSet->table;
    uint32_t hash = CalcTagHash(asTag);
    NoOpPreviousValueFunctor noop;
    if (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->pTable, hash, asTag, apDescriptor, noop)) {
        do {
            BSTScatterTableBase_Rehash_BSFixedString_BGSSoundDescriptorForm(table);
        } while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(table, table->pTable, hash, asTag, apDescriptor, noop));
    }
    return 1;
}
}   // namespace ns_BGSSoundTagSet_lambda_41efea92_operator_call

// @f4 0x1402df520  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_41efea92 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint8_t pad[0x18];
    Entry* pTable;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (pTable) {
            it.current = pTable;
            it.limit = pTable + uiSize;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (pTable)
            return pTable + uiSize;
        return 0;
    }
};

extern int BGSSoundTagSet_lambda_41efea92_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_41efea92(BSTScatterTableBase* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BGSSoundTagSet_lambda_41efea92_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_41efea92

// @f4 0x1402df5c0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const BSFixedString&, BGSSoundDescriptorForm*&) const;

// @f4 0x1402df630  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::KillTable(void (&)(const BSFixedString&, BGSSoundDescriptorForm* const&), bool);

// @f4 0x1402df6f0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const BSFixedString&, BGSSoundDescriptorForm* const&, BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402df860  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::SetAtImpl(const BSFixedString&, BGSSoundDescriptorForm* const&, BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402df900  bscore/BSTScatterTable.h:1679
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::BSTDefaultScatterTable(unsigned int);

// @f4 0x1402df940  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_BSFixedString_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void*);
template BSTHashMap<BSFixedString, BGSSoundDescriptorForm*>::BSTHashMap(unsigned int);

// @f4 0x1402df980  bscore/bsthashmap.h:153
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>>>::BSTHashMapBase(unsigned int);

// @f4 0x1402df9c0  bscore/BSTScatterTable.h:1593
template BSTScatterTable<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);

// @f4 0x1402dfa00  bscore/BSTScatterTable.h:1012
template BSTScatterTableBase<BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableTraits>::BSTScatterTableBase(unsigned int);

// @f4 0x1402dfb00  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSSoundDescriptorForm*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, BGSSoundDescriptorForm* const&);

// @f4 0x1402dfb30  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, BGSSoundDescriptorForm* const&);

// @f4 0x1402dfbf0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_ctor {
class BGSSoundTagSet;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundTagSet, 153>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(153, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_ctor

// @f4 0x1402dfc70  shared/tesforms/gameplay/BGSSoundTagSet.h:77
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BGSSoundTagSet_TagMapTESFileHelper_ctor(void* self) {
    BSFixedString_ctor(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}

// @f4 0x1402dfcd0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::~BSTScatterTableBase();

// @f4 0x1402dfde0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_dtor {
class BGSSoundTagSet;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(153);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_dtor

// @f4 0x1402dfea0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BGSSoundDescriptorForm(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1402dff00
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dff70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dffe0
namespace ns_BGSSoundTagSet_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSSoundTagSet_vftable[];
void BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSSoundTagSet_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSSoundTagSet_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BGSSoundDescriptorForm(reinterpret_cast<uint8_t*>(self) + 40);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSSoundTagSet_scalar_deleting_dtor

// @f4 0x1402e0050  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1402e0110  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, const BSFixedString&, BGSSoundDescriptorForm* const&);

// @f4 0x1402e0160  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSSoundDescriptorForm;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_BGSSoundDescriptorForm) {}
};

class BGSSoundTagSet : public TESForm {
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm*> soundTags;
public:
    BGSSoundTagSet() { cFormType = 153; }
    virtual ~BGSSoundTagSet();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402e0160
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundTagSet, 153>::Create();
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_Create

// @f4 0x1402e01e0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1402e0270  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x1402e02d0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::GetAtImpl(const BSFixedString&, BGSSoundDescriptorForm*&) const;

// @f4 0x1402e0370  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundTagSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(STAG_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormID

// @f4 0x1402e0380  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormName {
struct ConcreteFormFactory_BGSSoundTagSet_153 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSSoundTagSet_153_GetFormName(ConcreteFormFactory_BGSSoundTagSet_153* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundTagSet_153_GetFormName

// @f4 0x1402e0390  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x1402e03f0  shared/formcomponents/TESForm.h:235
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectCategory.
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory_BGSSoundTagSet_GetObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x1402e0400  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName {
struct ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName(ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectName

// @f4 0x1402e0410  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundTagSet factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(OBJECT_SOUND_TAG_SET);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_GetObjectType

// @f4 0x1402e0420  bscore/BSTScatterTable.h:171
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::GetOccupied(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x1402e0440  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::HashToEntry(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int);

// @f4 0x1402e0460  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int) const;

// @f4 0x1402e0480  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x1402e0490  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::InitializeTable(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x1402e04b0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::NoOpFunctor(const BSFixedString&, BGSSoundDescriptorForm* const&);

// @f4 0x1402e04c0  shared/tesforms/gameplay/BGSSoundTagSet.h:79
namespace ns_BGSSoundTagSet_TagMapTESFileHelper_QDescriptorAsForm {
// Stand-in for the pointed-to type until include/ defines it.
struct TagMapTESFileHelper {
    uint8_t unknown0[8];
    int uiDescriptorFormID;
    int QDescriptorAsForm();
};

// Reads the value through argument 1.
int TagMapTESFileHelper::QDescriptorAsForm() { return uiDescriptorFormID; }
}   // namespace ns_BGSSoundTagSet_TagMapTESFileHelper_QDescriptorAsForm

// @f4 0x1402e04d0  bscore/BSTScatterTable.h:1615
template const BSFixedString& BSTScatterTableDefaultKVStorage<BSFixedString, BGSSoundDescriptorForm*>::QKey() const;

// @f4 0x1402e04e0  bscore/BSTScatterTable.h:77
template const BSFixedString& BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1402e04f0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<BSFixedString, BGSSoundDescriptorForm*>::MapBase::QSize() const;

// @f4 0x1402e0500  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::QSizeImpl() const;

// @f4 0x1402e0510  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::QTerminatorAddr();

// @f4 0x1402e0520  bscore/BSTScatterTable.h:1616
template BGSSoundDescriptorForm* const& BSTScatterTableDefaultKVStorage<BSFixedString, BGSSoundDescriptorForm*>::QValue() const;

// @f4 0x1402e0530  bscore/BSTScatterTable.h:78
template BGSSoundDescriptorForm* const& BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1402e0540  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::Rehash();

// @f4 0x1402e0690  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableEntry*);

// @f4 0x1402e07e0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedString, BGSSoundDescriptorForm*>::TableBase::SetAtImpl(const BSFixedString&, BGSSoundDescriptorForm* const&);

// @f4 0x1429c0e00  shared/tesforms/gameplay/BGSSoundTagSet.cpp:20
extern void* sSoundTagSetFactory;
extern void* ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundTagSetFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundTagSetFactory()
{
	IFormFactory_RegisterFormFactory(0x99, &sSoundTagSetFactory);
	sSoundTagSetFactory = ConcreteObjectFormFactory_BGSSoundTagSet_153_122_8_vftable;
	atexit_atonexit(atexit_sSoundTagSetFactory);
}
