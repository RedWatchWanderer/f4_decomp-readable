// Functions of shared/tesforms/gameplay/BGSSoundKeywordMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/Counts.h"
#include "shared/DispatchView.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/Visitor.h"
#include "shared/ScatterEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/TESFullName.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "enums/OBJECT_TYPE.h"
#include "types/BGSSoundKeywordMapping.h"
#include "layout/BSTScatterTableKernel_unsigned_int_BGSSoundDescriptorForm.h"

// @f4 0x1402dad70  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:31
namespace ns_BGSSoundKeywordMapping_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the two maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm;
// src: PC_PDB_2019 (data name)
extern SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold;

// Which sound descriptor plays for a keyword.  src: PC_PDB_2019 (class name, field names)
class BGSSoundKeywordMapping : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSoundKeywordMapping();
    virtual ~BGSSoundKeywordMapping();
    // A BSTSet<BGSKeyword*> (the same layout as a map).  src: PC_PDB_2019 (field name)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy> KeywordSet;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm> ReverbDescMap;
    BGSSoundDescriptorForm* pDescriptor;
    BGSSoundDescriptorForm* pExteriorTail;
    BGSSoundDescriptorForm* pVATSDescriptor;
    float fVATSDescThreshold;
};

BGSSoundKeywordMapping::BGSSoundKeywordMapping() : pDescriptor(0), pExteriorTail(0), pVATSDescriptor(0)
{
    fVATSDescThreshold = fDefaultVATSDescriptorThreshold.uValue.f;
    formType = 0x94;
}
}   // namespace ns_BGSSoundKeywordMapping_ctor

// @f4 0x1402dadf0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:37
namespace ns_BGSSoundKeywordMapping_dtor {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct BGSSoundKeywordMapping
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSSoundKeywordMapping_vftable[];
void BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm(void* apThis);
void BSTScatterTableBase_dtor_BGSSoundKeywordMapping(void* apThis);
void TESForm_dtor(BGSSoundKeywordMapping* apThis);

void BGSSoundKeywordMapping_dtor(BGSSoundKeywordMapping* apThis)
{
	apThis->pVtable = BGSSoundKeywordMapping_vftable;
	BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm(&apThis->k58);
	BSTScatterTableBase_dtor_BGSSoundKeywordMapping(&apThis->k28);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSSoundKeywordMapping_dtor

// @f4 0x1402dae30  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:219
namespace ns_BGSSoundKeywordMapping_GetReverbDescriptor {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr { uint32_t Key; void* Value; BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext; };

struct BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ptr {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pTable;

    __forceinline BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* e = &pTable[hash & (uiSize - 1)];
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
    uint8_t pad0[0x58];
    BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint32_t auiReverbClass)
{
    void* value = 0;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* e = table->table.find(auiReverbClass);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BGSSoundKeywordMapping_GetReverbDescriptor

// @f4 0x1402db150  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:42
extern float fDefaultVATSDescriptorThreshold_uValue_str;

float BGSSoundKeywordMapping_InitializeData(BGSSoundKeywordMapping* self)
{
    self->pDescriptor = nullptr;
    self->pExteriorTail = nullptr;
    self->pVATSDescriptor = nullptr;
    const float value4 = fDefaultVATSDescriptorThreshold_uValue_str;
    self->fVATSDescThreshold = value4;
    return value4;
}

// @f4 0x1402db180  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:51
namespace ns_BGSSoundKeywordMapping_ClearData {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class BGSKeyword;
class BGSSoundDescriptorForm;

struct BSTScatterTableEntry {
    BGSKeyword* Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr {
    unsigned int Key;
    BGSSoundDescriptorForm* Value;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping(BGSKeyword* const& key, BGSKeyword* const& value);
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm(const unsigned int& key, BGSSoundDescriptorForm* const& value);

struct SoundKeywordTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;

    void ResetFreeEntries()
    {
        freeCount = 0;
        lastFree = 0;
    }
    const BSTScatterTableEntry* terminator;
    uint64_t allocator;
    BSTScatterTableEntry* entries;
};

struct SoundReverbTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* terminator;
    uint64_t allocator;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries;
};

class BGSSoundKeywordMapping {
    unsigned char formData[0x20];
    SoundKeywordTable soundKeywords;
    unsigned char keywordTablePadding[8];
    SoundReverbTable reverbs;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1402db180
void BGSSoundKeywordMapping::ClearData()
{
    if (soundKeywords.entries) {
        BSTScatterTableEntry* entry = soundKeywords.entries;
        for (uint32_t remaining = soundKeywords.size; remaining; ++entry) {
            --remaining;
            if (entry->pNext) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping(entry->Item, entry->Item);
                entry->pNext = nullptr;
            }
        }
        BSTScatterTableEntry* storage = soundKeywords.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        soundKeywords.size = 0;
        soundKeywords.entries = nullptr;
    } else {
        soundKeywords.size = 0;
    }
    soundKeywords.ResetFreeEntries();

    if (reverbs.entries) {
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entry = reverbs.entries;
        for (uint32_t remaining = reverbs.size; remaining; ++entry) {
            --remaining;
            if (entry->pNext) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm(entry->Key, entry->Value);
                entry->pNext = nullptr;
            }
        }
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* storage = reverbs.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        reverbs.entries = nullptr;
        reverbs.size = 0;
    } else {
        reverbs.size = 0;
    }
    reverbs.lastFree = reverbs.freeCount = reverbs.size;
}
}   // namespace ns_BGSSoundKeywordMapping_ClearData

// @f4 0x1402db2b0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:72
namespace ns_BGSSoundKeywordMapping_Load {
// src: RTTI (BGSSoundKeywordMapping, vtable slot 9). Loads a sound keyword
// mapping record from the plugin file: reads every chunk, adding keywords to
// a set and reverb-class sounds to a map.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t m_currentform_sFormVersion;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* pPtr;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashFormKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

static inline uint32_t HashReverbKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct KeywordSet
{
    void BSTScatterTableBase_Rehash_BGSSoundKeywordMapping();

    BSTScatterTableEntry* GetFreeEntry()
    {
        BSTScatterTableEntry* result = 0;
        if (uiFree) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                BSTScatterTableEntry* entry = &pTable[uiLastFree];
                if (!entry->pNext)
                    result = entry;
            } while (!result);
            --uiFree;
        }
        return result;
    }

    void Insert(uint64_t key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        for (;;) {
            BSTScatterTableEntry* table = pTable;
            if (table) {
                BSTScatterTableEntry* bucket = &table[size_t(hash) & (uiSize - 1)];
                if (!bucket->pNext) {
                    bucket->Item = key;
                    bucket->pNext = pTerminator;
                    --uiFree;
                    return;
                }
                BSTScatterTableEntry* entry = bucket;
                do {
                    if (entry->Item == key)
                        return;
                    entry = entry->pNext;
                } while (entry != pTerminator);
                BSTScatterTableEntry* freeEntry = GetFreeEntry();
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->Item, 0);
                    BSTScatterTableEntry* home = &table[size_t(residentHash) & (uiSize - 1)];
                    if (bucket == home) {
                        freeEntry->Item = key;
                        freeEntry->pNext = bucket->pNext;
                        bucket->pNext = freeEntry;
                    } else {
                        while (home->pNext != bucket)
                            home = home->pNext;
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->pNext = freeEntry;
                        bucket->pNext = pTerminator;
                        bucket->Item = key;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_BGSSoundKeywordMapping();
        }
    }

    uint32_t unk00;
    uint32_t uiSize;           // +0x04
    uint32_t uiFree;          // +0x08
    uint32_t uiLastFree;          // +0x0c
    BSTScatterTableEntry* pTerminator;   // +0x10
    uint64_t unk18;
    BSTScatterTableEntry* pTable;    // +0x20
};

struct BGSSoundKeywordMapping_ReverbMapTESFileHelper
{
    uint32_t uiReverbClass;
    uint32_t uiDescriptorFormID;
};

struct BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ptr
{
    bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(void* table, uint32_t hash, const uint32_t* key, const uint64_t* value, bool* inserted);
    void BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void*    pTerminator;
    uint64_t unk18;
    void*    pTable;            // +0x20
};

class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);
    void TESForm_SetInitialized(uint32_t value);

    uint64_t unk08[4];
};

class BGSSoundKeywordMapping : public TESForm
{
public:
    bool Load(TESFile* file);

    KeywordSet keywords;         // +0x28
    uint64_t unk50;
    BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ptr reverbSounds;      // +0x58
    uint64_t pDescriptor;              // +0x80
    uint64_t pExteriorTail;      // +0x88
    uint64_t pVATSDescriptor;        // +0x90
    float fVATSDescThreshold;             // +0x98
};

int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESFile_GetChunkDataStructStream_BGSSoundKeywordMapping(TESFile* file, BGSSoundKeywordMapping_ReverbMapTESFileHelper* entry);

bool BGSSoundKeywordMapping::Load(TESFile* apFile)
{
    uint32_t uitempInt = 0;
    TESForm_LoadForm(apFile);
    TESForm_SetInitialized(0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 'MANK':
            {
                uitempInt = 0;
                TESFile_GetChunkData_uint(apFile, &uitempInt, 4);
                uint64_t key = uitempInt;
                KeywordSet* set = &keywords;
                uint32_t hash = HashFormKey(key);
                for (;;) {
                    BSTScatterTableEntry* table = set->pTable;
                    if (table) {
                        BSTScatterTableEntry* bucket = &table[size_t(hash) & (set->uiSize - 1)];
                        if (!bucket->pNext) {
                            BSTScatterTableEntry* end = set->pTerminator;
                            bucket->Item = key;
                            bucket->pNext = end;
                            --set->uiFree;
                            goto inserted;
                        }
                        BSTScatterTableEntry* helper = bucket;
                        do {
                            if (helper->Item == key)
                                goto inserted;
                            helper = helper->pNext;
                        } while (helper != set->pTerminator);
                        BSTScatterTableEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            BSTScatterTableEntry* home = &table[size_t(HashFormKey(bucket->Item)) & (set->uiSize - 1)];
                            if (bucket == home) {
                                BSTScatterTableEntry* next = bucket->pNext;
                                freeEntry->Item = key;
                                freeEntry->pNext = next;
                                bucket->pNext = freeEntry;
                            } else {
                                while (home->pNext != bucket)
                                    home = home->pNext;
                                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                                home->pNext = freeEntry;
                                bucket->pNext = set->pTerminator;
                                bucket->Item = key;
                            }
                            goto inserted;
                        }
                    }
                    set->BSTScatterTableBase_Rehash_BGSSoundKeywordMapping();
                }
            inserted:;
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* ptemplate = GetObjectTemplate();
                if (ptemplate)
                    BGSMod_Template_Items_Load(ptemplate, apFile);
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(apFile);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->m_actualChunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(apFile);
            break;
        case 'MAND':
            {
                uitempInt = 0;
                TESFile_GetChunkData_uint(apFile, &uitempInt, 4);
                pDescriptor = uitempInt;
            }
            break;
        case 'MANE':
            {
                uitempInt = 0;
                TESFile_GetChunkData_uint(apFile, &uitempInt, 4);
                pExteriorTail = uitempInt;
            }
            break;
        case 'MANV':
            {
                uitempInt = 0;
                TESFile_GetChunkData_uint(apFile, &uitempInt, 4);
                pVATSDescriptor = uitempInt;
            }
            break;
        case 'MANT':
            TESFile_GetChunkData_uint(apFile, &fVATSDescThreshold, 4);
            break;
        case 'MANR':
            {
                BGSSoundKeywordMapping_ReverbMapTESFileHelper helper = { 0, 0 };
                TESFile_GetChunkDataStructStream_BGSSoundKeywordMapping(apFile, &helper);
                uint64_t reverb = helper.uiDescriptorFormID;
                uint32_t hash = HashReverbKey(helper.uiReverbClass);
                bool inserted;
                while (!reverbSounds.BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(reverbSounds.pTable, hash, &helper.uiReverbClass, &reverb, &inserted))
                    reverbSounds.BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm();
            }
            break;
        case 'NRTP':
            LoadPattern(apFile);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_BGSSoundKeywordMapping_Load

// @f4 0x1402dbbf0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:161
namespace ns_BGSSoundKeywordMapping_lambda_40111c93_operator_call {
struct TESForm;
struct TESFile;

extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* BGSKeyword_RTTI_Type_Descriptor;
extern "C" TESFile* TESForm_GetFile(TESForm* form, int32_t fileIndex);
extern "C" void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void* RTDynamicCast(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* out, TESForm* form, int32_t flags);
extern "C" bool BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(void* self, void* list, uint32_t formID, TESForm** first, TESForm** second, struct NoOpPreviousValueFunctor* scratch);
extern "C" void BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(void* self);

struct Iterable
{
    void* unk00;
    void* unk08;
    void* pTerminator;
    void* unk18;
    void* pTable;
};

struct Wrapper
{
    void* unk00;
    Iterable item;
};

struct Owner
{
    TESForm* __this;
    Wrapper* initializedSet;
};

int BGSSoundKeywordMapping_lambda_40111c93_operator_call(Owner* owner, TESForm* apKeyword)
{
    TESForm* ownerForm = owner->__this;
    uint32_t uitempID = (uint32_t)(uint64_t)apKeyword;

    if (uitempID != 0 && ownerForm != 0)
    {
        TESFile* file = TESForm_GetFile(ownerForm, -1);
        TESForm_AddCompileIndex(&uitempID, file);
        apKeyword = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(uitempID), 0, &TESForm_RTTI_Type_Descriptor, &BGSKeyword_RTTI_Type_Descriptor, 0);
        if (apKeyword == 0)
            return BSContainer::Continue;
    }

    Iterable* item = &owner->initializedSet->item;
    uint32_t resolved;
    BSCRC32_GenerateCRC_uint64(&resolved, apKeyword, 0);
    uint32_t id = resolved;

    NoOpPreviousValueFunctor scratch;
    while (!BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(item, item->pTable, id, &apKeyword, &apKeyword, &scratch))
        BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(item);

    return BSContainer::Continue;
}
}   // namespace ns_BGSSoundKeywordMapping_lambda_40111c93_operator_call

// @f4 0x1402dbd20  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:173
namespace ns_BGSSoundKeywordMapping_lambda_5c8ec54b_operator_call {
class TESFile;
class TESForm
{
public:
    TESFile* GetFile(int);
    static void AddCompileIndex(unsigned int&, TESFile*);
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef K key_type;
    typedef V value_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    struct NoOpPreviousValueFunctor {};
    template <class F>
    bool SetAt(typename Traits::entry_type*, unsigned int, const typename Traits::key_type&,
               const typename Traits::value_type&, F&);

    unsigned int uiSize;                       // guess
    unsigned int uiFree;                       // guess
    unsigned int uiLastFree;                   // guess
    typename Traits::entry_type* pTerminator;  // guess
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    void Rehash();
    typename Traits::allocator_type allocator;
    typename Traits::entry_type* pTable;

public:
    // Name is a guess; the symbols have no out-of-line copy.
    void InsertHashedKey(unsigned int hashKey, const typename Traits::key_type& key, const typename Traits::value_type& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, hashKey, 0);
        const unsigned int hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage> SoundEntry;
typedef BSTScatterTableTraits<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SoundEntry>, 8> SoundTraits;

// The real map type is not in the symbols: the table argument is a stand-in.
template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

typedef BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSSoundDescriptorForm*,
    BSTScatterTableBase<SoundTraits> > > SoundMap;

// The capture member names are inferred.
struct SoundMapCapture
{
    unsigned int& formID;
    TESForm* form;
    SoundMap& map;
};

// src: PC_PDB_2019 0x1402dbd20
int BGSSoundKeywordMapping_lambda_5c8ec54b_operator_call(const SoundMapCapture& capture, unsigned int auiKey, BGSSoundDescriptorForm* apDescriptor)
{
    const unsigned int key = auiKey;
    const unsigned int rawID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apDescriptor));
    TESForm* form = capture.form;
    unsigned int& id = capture.formID;
    id = rawID;
    if (rawID && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        apDescriptor = BGSAudio::GetSoundDescriptor(id);
        if (!apDescriptor)
            return BSContainer::Continue;
    }
    capture.map.InsertHashedKey(key, auiKey, apDescriptor);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSoundKeywordMapping_lambda_5c8ec54b_operator_call

// @f4 0x1402dbe10  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:195
namespace ns_BGSSoundKeywordMapping_lambda_e2569c66_operator_call {
struct Object;
struct Type1_0;
struct Elem2_8;

struct Object
{
	Type1_0* rankedKeywordA;
};

struct Type1_0
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem2_8
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BGSAudio_GetSoundKeywordPriority(unsigned __int64);

unsigned int BGSSoundKeywordMapping_lambda_e2569c66_operator_call(Object* apThis, unsigned __int64 apKeyword)
{
	unsigned int soundKeywordPriority = BGSAudio_GetSoundKeywordPriority(apKeyword);
	Type1_0* v0 = apThis->rankedKeywordA;
	unsigned int capacity2 = v0->k0.capacity;
	unsigned int v2 = (unsigned int)soundKeywordPriority;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->rankedKeywordA->k0);
	unsigned int r1 = v0->k18.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem2_8* v3 = (Elem2_8*)&((Elem2_8*)v0->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	v3->u0 = v2;
	v3->u8 = apKeyword;
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_BGSSoundKeywordMapping_lambda_e2569c66_operator_call

// @f4 0x1402dbed0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:209
namespace ns_BGSSoundKeywordMapping_lambda_40f4a315_operator_call {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct BSTTuple_unsigned_int_BGSKeyword_ptr
{
    char pad00[8];
    void* Second;                // 0x08
};

struct Holder
{
    ScrapArray* arOutputArray;

    int BGSSoundKeywordMapping_lambda_40f4a315_operator_call(BSTTuple_unsigned_int_BGSKeyword_ptr* source);
};

int Holder::BGSSoundKeywordMapping_lambda_40f4a315_operator_call(BSTTuple_unsigned_int_BGSKeyword_ptr* arRankedKW)
{
    ScrapArray* a = arOutputArray;
    uint32_t capacity = a->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (a->data + index) void*(arRankedKW->Second);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSoundKeywordMapping_lambda_40f4a315_operator_call

// @f4 0x1402dbf40  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_uint_BGSKeyword {
class BGSKeyword;

struct BSTTuple_unsigned_int_BGSKeyword_ptr
{
    BSTTuple_unsigned_int_BGSKeyword_ptr(uint32_t aKey, const BGSKeyword* aKeyword) : First(aKey), Second(aKeyword) {}

    uint32_t First;                   // 0x00
    const BGSKeyword* Second;      // 0x08
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                     // 0x00
    BSTTuple_unsigned_int_BGSKeyword_ptr* data;        // 0x08
    uint32_t capacity;              // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;              // 0x18
};

uint32_t BSTArray_Add_uint_BGSKeyword(ScrapArray* array, uint32_t aP0, const BGSKeyword* aP1)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t iindex = array->base.AddUninitialized(functor, capacity, sizeof(BSTTuple_unsigned_int_BGSKeyword_ptr));
    if (iindex != 0xffffffff)
        new (array->data + iindex) BSTTuple_unsigned_int_BGSKeyword_ptr(aP0, aP1);
    return iindex;
}
}   // namespace ns_BSTArray_Add_uint_BGSKeyword

// @f4 0x1402dbfb0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_838ded05 {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct BSTTuple_unsigned_int_BGSKeyword_ptr
{
    unsigned int First;
    const BGSKeyword* Second;
};

struct KeywordTupleArray
{
    void* pAllocator;
    BSTTuple_unsigned_int_BGSKeyword_ptr* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare
{
};

unsigned int ArrayPartitionRecursive_lambda_838ded05(KeywordTupleArray& arArray, KeywordTupleCompare& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const BSTTuple_unsigned_int_BGSKeyword_ptr& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.First - arArray.pData[high].First) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.First - arArray.pData[low].First) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(BSTTuple_unsigned_int_BGSKeyword_ptr));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(BSTTuple_unsigned_int_BGSKeyword_ptr));
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_838ded05

// @f4 0x1402dc0a0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_838ded05 {
uint32_t ArrayPartitionRecursive_lambda_838ded05(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_lambda_838ded05(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivotPosition = ArrayPartitionRecursive_lambda_838ded05(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivotPosition != 0)
                ArrayQuickSortRecursive_lambda_838ded05(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
            if (pivotPosition >= arArray->count - 1)
                break;
            aiLowIndex = pivotPosition + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_838ded05

// @f4 0x1402dc180  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_40111c93 {
extern "C" uint32_t BGSSoundKeywordMapping_lambda_40111c93_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTSetBase* table, void* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSSoundKeywordMapping_lambda_40111c93_operator_call(arFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_40111c93

// @f4 0x1402dc220  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_40f4a315 {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

struct Entry {
    uint64_t a;
    uint64_t b;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

class EntryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }
};

int BSTArray_ForEach_lambda_40f4a315(EntryArray* arr, ScrapArray** holder)
{
    for (const Entry& entry : *arr) {
        ScrapArray* dst = *holder;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint64_t* slot = (uint64_t*)dst->data + index;
            if (slot) {
                *slot = entry.b;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_40f4a315

// @f4 0x1402dc2f0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_e2569c66 {
void BSTScatterTableBase_ForEachImpl_lambda_e2569c66(void* self, void** value);

void BSTSetBase_ForEach_lambda_e2569c66(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_e2569c66((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_e2569c66

// @f4 0x1402dc310  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c8ec54b {
struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr {
    int Key;
    void* Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* current, const BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* limit) { return current < limit && !current->pNext; }

struct EntryIterator {
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* current;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->pNext);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries;
};

int BGSSoundKeywordMapping_lambda_5c8ec54b_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_5c8ec54b(EntryTable* table, Visitor* aFunctor)
{
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = BGSSoundKeywordMapping_lambda_5c8ec54b_operator_call(aFunctor, it.current->Key, it.current->Value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c8ec54b

// @f4 0x1402dc3b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40111c93 {
uint32_t BGSSoundKeywordMapping_lambda_40111c93_operator_call(Visitor* visitor, void* item);

// One slot of the set: the item and the chain link, which is null while the slot is free.
struct SetEntry {
    void* item;
    SetEntry* next;
};

// Walks the used slots of a set.
struct SetIterator {
    SetIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    SetIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    SetEntry* entry;
    SetEntry* end;
};

// Passes each item on to a visitor.
struct VisitItem {
    uint32_t operator()(void* item) const { return BGSSoundKeywordMapping_lambda_40111c93_operator_call(visitor, item); }

    Visitor* visitor;
};

// Scatter table of pointers.  src: modding community (BSTScatterTable layout)
struct PointerSet {
    void BSTScatterTableBase_ForEachImpl_lambda_40111c93(VisitItem& functor);

    SetIterator begin()
    {
        SetIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    SetEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;
};

// Calls the functor for every item of the set until it answers something other than 1 (go on).
void PointerSet::BSTScatterTableBase_ForEachImpl_lambda_40111c93(VisitItem& aFunctor)
{
    SetIterator it = begin();
    SetEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = aFunctor(it.entry->item);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40111c93

// @f4 0x1402dc450  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2569c66 {
// src: PDB 1.10.155
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
// src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];


namespace BGSAudio {
    unsigned int GetSoundKeywordPriority(const BGSKeyword& a_keyword);
}

// src: PDB 1.10.155
struct BSTScatterTableEntry {
    const BGSKeyword* Item;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase {
    uint32_t unused00;
    uint32_t uiSize;
    uint8_t  pad08[0x18];
    BSTScatterTableEntry* pTable;
};

// src: PDB 1.10.155
struct RankedKeyword {
    uint32_t First;
    const BGSKeyword* Second;
};

// src: PDB 1.10.155
struct ScrapArrayFunctor {
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// src: PDB 1.10.155
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct Lambda {
    BSScrapArray* rankedKeywordA;
};

// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const Lambda* rFunctor;
};

// src: PC_PDB_2019 0x1402dc450
void BSTScatterTableBase_ForEachImpl_lambda_e2569c66(BSTScatterTableBase* set, const SetForEachConstShimFunctor* aFunctor)
{
    BSTScatterTableEntry* pTable = set->pTable;
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];

    while (current != end) {
        const BGSKeyword* keyword = current->Item;
        const Lambda* rFunctor = aFunctor->rFunctor;
        uint32_t soundKeywordPriority = BGSAudio::GetSoundKeywordPriority(*keyword);
        BSScrapArray* rankedKeywordA = rFunctor->rankedKeywordA;
        uint32_t uiAllocSize = rankedKeywordA->capacity;
        uint32_t priority = soundKeywordPriority;

        ScrapArrayFunctor functor;
        functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = rankedKeywordA;

        uint32_t index = rankedKeywordA->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            uiAllocSize,
            sizeof(RankedKeyword));
        functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

        if (index != 0xFFFFFFFFu) {
            uint64_t offset = (uint64_t)index * sizeof(RankedKeyword);
            RankedKeyword* slot = reinterpret_cast<RankedKeyword*>(
                reinterpret_cast<char*>(rankedKeywordA->data) + offset);
            if (slot != nullptr) {
                slot->First = priority;
                slot->Second = keyword;
            }
        }

        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2569c66

// @f4 0x1402dc570  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t Key;
	void* Value;
	TableEntry* pNext;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	TableEntry* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSSoundKeywordMapping(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->Value;
	return ok;
}

// @f4 0x1402dc5e0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSSoundKeywordMapping {
struct BSStreamer_ScrapStreamer
{
    void* BufferA;          // 0x00
    uint32_t uiSize;     // 0x08
    uint8_t* pLoc;      // 0x10: read cursor
    uint16_t usVersion;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *pLoc++;
    }
};

BSStreamer_ScrapStreamer* BSStreamer_ScrapAllocator_Allocate(BSStreamer_ScrapStreamer* self) throw();
void BSStreamer_ScrapAllocator_Free(BSStreamer_ScrapStreamer* self) throw();

class BGSSoundKeywordMapping
{
public:
    struct ReverbMapTESFileHelper
    {
        uint32_t uiReverbClass;
        uint32_t uiDescriptorFormID;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    char pad00[0x2b0];
    uint16_t m_currentform_sFormVersion;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t m_actualChunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402dc5e0
template <class T>
bool TESFile::GetChunkDataStructStream(T& aStruct)
{
    BSStreamer_ScrapStreamer buffer;
    buffer.uiSize = m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.pLoc = static_cast<uint8_t*>(buffer.BufferA);
    buffer.usVersion = m_currentform_sFormVersion;
    bool bres = GetChunkData(buffer.BufferA, buffer.uiSize);
    if (bres) {
        buffer.Read(&aStruct.uiReverbClass);
        buffer.Read(&aStruct.uiDescriptorFormID);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return bres;
}

template bool TESFile::GetChunkDataStructStream<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSSoundKeywordMapping

// @f4 0x1402dc6c0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BGSSoundDescriptorForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BGSSoundDescriptorForm(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSSoundDescriptorForm
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402dc780  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSoundKeywordMapping {
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSSoundKeywordMapping(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        for (uint32_t uisize = table->count; uisize-- != 0;) {
            if (pentry->pNext) {
                aFunctor(pentry, pentry);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSoundKeywordMapping

// @f4 0x1402dc840  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_838ded05 {
uint32_t ArrayPartitionRecursive_lambda_838ded05(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_lambda_838ded05(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_lambda_838ded05(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_lambda_838ded05(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_838ded05(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_lambda_838ded05(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_lambda_838ded05

// @f4 0x1402dc8c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entry, BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pentry = BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor

// @f4 0x1402dca30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping {
struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundKeywordMapping(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1402dca30
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundKeywordMapping(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping

// @f4 0x1402dcb60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSSoundDescriptorForm_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSSoundDescriptorForm_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSSoundDescriptorForm_BSTScatterTableKernel

// @f4 0x1402dcbf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping {
void BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping

// @f4 0x1402dcca0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcd10  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcda0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ctor {
void BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void* apThis, unsigned int);

void* BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ctor(void* apThis, unsigned int auiSize)
{
	BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(apThis, auiSize);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_BGSSoundDescriptorForm_ctor

// @f4 0x1402dcde0  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void*, unsigned int);

void* BSTHashMap_ctor_uint_BGSSoundDescriptorForm(void* apArg1, unsigned int auiBaseSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(ptr, auiBaseSize);
    return apArg1;
}

// @f4 0x1402dce20  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_uint_BGSSoundDescriptorForm_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void*, unsigned int);

void* BSTHashMapBase_ctor_uint_BGSSoundDescriptorForm_BSTDefaultScatterTable(void* apArg1, unsigned int auiBaseSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(ptr, auiBaseSize);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_uint_BGSSoundDescriptorForm_BSTDefaultScatterTable

// @f4 0x1402dce60  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage {
void BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(void* apThis, unsigned int);

void* BSTScatterTable_ctor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage(void* apThis, unsigned int auiSize)
{
	BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(apThis, auiSize);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage

// @f4 0x1402dcea0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BGSKeyword {
void BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(void* apThis, unsigned int);

void* BSTScatterTable_ctor_BGSKeyword(void* apThis, unsigned int auiSize)
{
	BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(apThis, auiSize);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BGSKeyword

// @f4 0x1402dcee0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr
{
    void* key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;
};

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    const void* sentinel;
    void* allocator;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm;

inline BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* AllocateEntries(uint32_t capacity)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr) * capacity, 0, false));
}

ScatterTable* BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(ScatterTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize)
    {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize && steps--)
            capacity *= 2;
    }
    else
        capacity = 0;

    table->capacity = capacity;
    table->available = capacity;
    table->freeHint = capacity;
    table->sentinel = &BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm;

    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries = auiSize ? AllocateEntries(capacity) : 0;
    table->entries = entries;
    if (auiSize && entries)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; --remaining, ++entries)
            entries->pNext = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1402dcfe0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern char BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
BSTScatterTableBase* BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(BSTScatterTableBase* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->uiSize = capacity;
    table->uiFree = capacity;
    table->uiLastFree = capacity;
    table->pTerminator = reinterpret_cast<BSTScatterTableEntry*>(&BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy);
    BSTScatterTableEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<BSTScatterTableEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->pTable = entries;
    if (auiSize != 0 && entries && table->uiSize) {
        uint32_t remaining = table->uiSize;
        for (BSTScatterTableEntry* entry = entries; remaining; --remaining, ++entry)
            entry->pNext = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy

// @f4 0x1402dd220  bscore/bstset.h:192
namespace ns_BSTSet_BGSKeyword_BSTScatterTableDefaultHashPolicy_ctor {
void BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(void*, unsigned int);

void* BSTSet_BGSKeyword_BSTScatterTableDefaultHashPolicy_ctor(void* apArg1, unsigned int auiSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(ptr, auiSize);
    return apArg1;
}
}   // namespace ns_BSTSet_BGSKeyword_BSTScatterTableDefaultHashPolicy_ctor

// @f4 0x1402dd260  bscore/bstset.h:60
namespace ns_BSTSetBase_ctor_BGSKeyword {
void BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(void*, unsigned int);

void* BSTSetBase_ctor_BGSKeyword(void* apArg1, unsigned int auiSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSKeyword_BSTSetKeyValuePolicy(ptr, auiSize);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_BGSKeyword

// @f4 0x1402dd2c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_ctor {
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(148, this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_ctor

// @f4 0x1402dd380
namespace ns_BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_dtor {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintBGSKeywordArrayScrap::BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_BGSKeyword_dtor

// @f4 0x1402dd3b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_dtor {
struct BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator::BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_dtor

// @f4 0x1402dd450  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm

// @f4 0x1402dd510  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundKeywordMapping {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSSoundKeywordMapping(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        for (uint32_t remaining = container->counts.count; remaining-- != 0;) {
            if (entry->resource) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping(entry, entry);
                entry->resource = 0;
            }
            ++entry;
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundKeywordMapping

// @f4 0x1402dd660  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_dtor {
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(148);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_dtor

// @f4 0x1402dd7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr
{
    void* vtable;
    uint64_t Value;
    void* pNext;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* object, unsigned int flags)
{
    object->pNext = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage

// @f4 0x1402dd810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundKeywordMapping {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSKeyword*, (a set: no value)>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Item;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundKeywordMapping(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundKeywordMapping(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundKeywordMapping

// @f4 0x1402dd860
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* ConcreteFormFactory_BGSSoundKeywordMapping_148_scalar_deleting_dtor(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd8d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundKeywordMapping {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundKeywordMapping(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSSoundKeywordMapping
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd940
namespace ns_BGSSoundKeywordMapping_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct BGSSoundKeywordMapping
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSSoundKeywordMapping_vftable[];
void BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm(void* apThis);
void BSTScatterTableBase_dtor_BGSSoundKeywordMapping(void* apThis);
void TESForm_dtor(BGSSoundKeywordMapping* apThis);

BGSSoundKeywordMapping* BGSSoundKeywordMapping_scalar_deleting_dtor(BGSSoundKeywordMapping* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSSoundKeywordMapping_vftable;
	BSTScatterTableBase_dtor_uint_BGSSoundDescriptorForm(&apThis->k58);
	BSTScatterTableBase_dtor_BGSSoundKeywordMapping(&apThis->k28);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSSoundKeywordMapping_scalar_deleting_dtor

// @f4 0x1402dd9d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_uint_BGSKeyword {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintBGSKeywordArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,BGSKeyword*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_uint_BGSKeyword

// @f4 0x1402dda10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct UintBGSSoundDescriptorFormEntry {
    uint32_t key;
    void* value;
    UintBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>>
struct UintBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSSoundDescriptorFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(UintBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundDescriptorForm_BSTScatterTableDefaultKVStorage

// @f4 0x1402dda60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundKeywordMapping {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSoundKeywordMapping(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundKeywordMapping

// @f4 0x1402ddb30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Clear

// @f4 0x1402ddc00  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_Create {
class MemoryManager;
class BGSSoundKeywordMapping;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSSoundKeywordMapping* BGSSoundKeywordMapping_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)> {
public:
    virtual BGSSoundKeywordMapping* Create();
};

// src: RTTI identifies the form factory specialization.
BGSSoundKeywordMapping* ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xa0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSSoundKeywordMapping_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_Create

// @f4 0x1402ddc50  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSSoundDescriptorForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x1402ddc90  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundKeywordMapping {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSoundKeywordMapping(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundKeywordMapping

// @f4 0x1402ddd70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundKeywordMapping_2 {
// One entry of the hash map: key, value, chain link.
struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr {
    uint32_t Key;            // 00
    void* Value;             // 08
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct BSTScatterTableKernel {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pTerminator;   // 10 (end of chain)

    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel_GetAt_BGSSoundKeywordMapping_2(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BGSSoundKeywordMapping_2(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* presult = NULL;
    if (apTable != NULL)
    {
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != NULL && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundKeywordMapping_2

// @f4 0x1402dddd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSSoundDescriptorForm {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t key, uint32_t seed);

// One bucket of a BSTScatterTable<uint32_t, void*>.
struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr
{
    uint32_t Key;              // 00
    void* Value;               // 08
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;   // 10
};

// A BSTScatterTable keyed by uint32_t with pointer values.
struct PointerScatterTable
{
    bool GetValue(const uint32_t& key, void*& value);

    uint32_t pad00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* sentinel; // 10
    void* allocator;           // 18
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries;  // 20
};

// src: reasoned name (BSTScatterTable lookup: CRC32 of the key, bucket walk to the end-of-chain sentinel,
// copies the value out when found).
bool PointerScatterTable::GetValue(const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, aKey, 0);
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* found = 0;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        aValue = found->Value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSSoundDescriptorForm

// @f4 0x1402dde60  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundKeywordMappingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(KSSM_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_GetFormID

// @f4 0x1402dde70  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_GetFormName {
struct ConcreteFormFactory_BGSSoundKeywordMapping_148
{
    void* unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSSoundKeywordMapping_148_GetFormName(ConcreteFormFactory_BGSSoundKeywordMapping_148* self)
{
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSSoundKeywordMapping_148_GetFormName

// @f4 0x1402dde80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm {
// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BGSSoundDescriptorForm*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BGSSoundDescriptorForm_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm

// @f4 0x1402ddee0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundKeywordMapping {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundKeywordMapping(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundKeywordMapping

// @f4 0x1402ddf30  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundKeywordMapping {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundKeywordMappingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_AUDIO);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSSoundKeywordMapping

// @f4 0x1402ddf40  shared/formcomponents/TESForm.h:233
// ConcreteObjectFormFactory virtual slot 4: returns a stored pointer. // src: RTTI (owner in pack.json)

void* ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_GetObjectName(void* self)
{
    return *(void**)((char*)self + 8);
}

// @f4 0x1402ddf50  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundKeywordMapping factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(OBJECT_KEYWORD_SOUND_MAPPING);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_GetObjectType

// @f4 0x1402ddf60  bscore/BSTScatterTable.h:171
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* pNext;
};

Node* BSTScatterTableKernel_GetOccupied_uint_BGSSoundDescriptorForm(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}

// @f4 0x1402ddf80  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundKeywordMapping {
// BSTScatterTableKernel_GetOccupied_BGSSoundKeywordMapping: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BGSSoundKeywordMapping(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundKeywordMapping

// @f4 0x1402ddfa0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSoundKeywordMapping(layout::BSTScatterTableKernel_unsigned_int_BGSSoundDescriptorForm* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1402ddfc0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSoundKeywordMapping_2(layout::BSTScatterTableKernel_unsigned_int_BGSSoundDescriptorForm* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1402ddfe0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSKeyword_BSTSetKeyValuePolicy(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x1402de000  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(layout::BSTScatterTableKernel_unsigned_int_BGSSoundDescriptorForm* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

// @f4 0x1402de010  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTSetKeyValuePolicy(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x1402de020  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSSoundKeywordMapping {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BGSSoundKeywordMapping(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BGSSoundKeywordMapping

// @f4 0x1402de0a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSSoundDescriptorForm

// @f4 0x1402de0b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping {
void BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundKeywordMapping

// @f4 0x1402de0c0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSSoundDescriptorForm_QKey(void* self) { return self; }

// @f4 0x1402de0d0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BGSSoundDescriptorForm(void* self) { return self; }

// @f4 0x1402de0e0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_BGSKeyword_BGSKeyword_BSTSetKeyValuePolicy_QKey(void* self) { return self; }

// @f4 0x1402de0f0  bscore/bstset.h:32
// Returns the object itself.
void* BSTSetKeyValuePolicy_BGSKeyword_BGSKeyword_QKey(void* self) { return self; }

// @f4 0x1402de100  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_uint_BGSSoundDescriptorForm(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1402de110  bscore/bstset.h:91
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize_BGSKeyword(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1402de120  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_uint_BGSSoundDescriptorForm {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_uint_BGSSoundDescriptorForm(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_uint_BGSSoundDescriptorForm

// @f4 0x1402de130  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_BSTSetKeyValuePolicy {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSKeyword_BSTSetKeyValuePolicy(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_BSTSetKeyValuePolicy

// @f4 0x1402de140  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSSoundDescriptorForm {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_BGSSoundDescriptorForm()
{
    return BSTScatterTableKernel_deadbeef_uint_BGSSoundDescriptorForm;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSSoundDescriptorForm

// @f4 0x1402de150  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BSTSetKeyValuePolicy {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BSTSetKeyValuePolicy()
{
    return BSTScatterTableKernel_deadbeef_BGSKeyword_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BSTSetKeyValuePolicy

// @f4 0x1402de160  bscore/BSTScatterTable.h:1616
struct Accessor
{
    void* unk00;
    void* Value;
};

void** BSTScatterTableDefaultKVStorage_QValue_uint_BGSSoundDescriptorForm(Accessor* self)
{
    return &self->Value;
}

// @f4 0x1402de170  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_BGSSoundDescriptorForm {
struct Object
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableEntry_QValue_uint_BGSSoundDescriptorForm(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BGSSoundDescriptorForm

// @f4 0x1402de180  bscore/BSTScatterTable.h:78
// Returns the object itself.
void* BSTScatterTableEntry_BGSKeyword_BGSKeyword_BSTSetKeyValuePolicy_QValue(void* self) { return self; }

// @f4 0x1402de190  bscore/bstset.h:33
// Returns the object itself.
void* BSTSetKeyValuePolicy_BGSKeyword_BGSKeyword_QValue(void* self) { return self; }

// @f4 0x1402de1a0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402de2b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSoundKeywordMapping {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Item;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BGSSoundKeywordMapping
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping_2(Table_BSTScatterTableBase_Rehash_BGSSoundKeywordMapping* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(Table_BSTScatterTableBase_Rehash_BGSSoundKeywordMapping* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping_2(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundKeywordMapping

// @f4 0x1402de420  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSKeyword_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSKeyword_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1402de470  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint_BGSSoundDescriptorForm(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator

// @f4 0x1402de5c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping_2 {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping_2(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping_2

// @f4 0x1402de760  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSSoundDescriptorForm_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSSoundDescriptorForm(map);
    }
}

// @f4 0x1402de7f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundKeywordMapping(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSoundKeywordMapping(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundKeywordMapping_2

// @f4 0x1402de8e0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t itemSize);

struct BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    uint8_t* pBuffer;
};

extern "C" void BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Swap(BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator* self, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t* base = self->pBuffer;
    void* dest = base + (static_cast<uint64_t>(aiIndex1) << 4);
    void* src = base + (static_cast<uint64_t>(aiIndex2) << 4);
    uint8_t out[16];
    BSTArrayInternal_SwapElements(dest, src, out, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_BGSKeyword_BSScrapArrayAllocator_Swap

// @f4 0x1402dea60  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_unsigned_int_BGSKeyword_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_unsigned_int_BGSKeyword_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_unsigned_int_BGSKeyword_16_Swap

// @f4 0x1429c0dd0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:24
extern void* sSoundKeywordMappingFactory;
extern void* ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundKeywordMappingFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundKeywordMappingFactory()
{
	IFormFactory_RegisterFormFactory(0x94, &sSoundKeywordMappingFactory);
	sSoundKeywordMappingFactory = ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_vftable;
	atexit_atonexit(atexit_sSoundKeywordMappingFactory);
}
