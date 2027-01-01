#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <new>
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/ScrapHeap.h"
#include "types/TESFullName.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSMusicType.h"
#include "types/TESFaction.h"
#include "types/BGSEncounterZone.h"
#include "types/QueuedPromoteLocationReferencesTask.h"

extern __declspec(thread) unsigned etMemContextS;

// Restores the previous memory context on exit.
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
public:
    char fileState[0x2b0];
    unsigned short m_currentform_sFormVersion;
    char chunkHeader[6];
    unsigned m_actualChunkSize;  // 0x2b8
    unsigned m_filesize;
    unsigned m_fileoffset;  // 0x2c0
};
class TESNPC : public TESForm {
};
class TESWorldSpace;
class BGSLocation;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// The member returns its handle through the storage passed after this.
extern ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* self, ObjectRefHandle* result);

// Only the low byte of the returned form type is compared.
extern int TESFile_GetTESForm(TESFile* self);                                // TESFile::GetTESForm
extern TESFile* TESForm_GetFile(const TESForm* self, int aiIndex);        // TESForm::GetFile
extern void TESForm_LoadForm(TESForm* self, TESFile* apFile);              // TESForm::LoadForm
extern void TESForm_SetInitialized(TESForm* self, bool abInit);                  // TESForm::SetInitialized
extern TESFile* TESForm_GetOwnerMaster(const TESForm* self);                     // TESForm::GetOwnerMaster
// Chunk tags are compared as signed 32-bit values.
extern int TESFile_GetTESChunk(TESFile* self);                                // TESFile::GetTESChunk
extern MemoryManager& MemoryManager_Instance();                                  // MemoryManager::Instance (the kept copy)
extern void* ScrapHeap_Allocate(ScrapHeap* self, unsigned __int64 aSize, unsigned __int64 aAlignment);  // ScrapHeap::Allocate
extern void ScrapHeap_Deallocate(ScrapHeap* self, void* apMem);                // ScrapHeap::Deallocate
extern bool TESFile_GetChunkData_uint(TESFile* self, void* apData, unsigned int auiMaxSize);  // TESFile::GetChunkData
extern void TESForm_AddCompileIndex(unsigned int& aiID, TESFile* apFile);         // TESForm::AddCompileIndex
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);                 // TESForm::GetFormByNumericID
extern void TESWorldSpace_SetLocationForCellKey(TESWorldSpace* self, unsigned int auiKey, BGSLocation* apLoc);  // TESWorldSpace::SetLocationForCellKey
extern void BSCRC32_GenerateCRC_2(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);  // BSCRC32::GenerateCRC
extern void TESForm_LoadVMData(const TESForm* self, TESFile* apFile);        // TESForm::LoadVMData
extern void TESFullName_LoadFullNameChunk(TESFullName* apFullName, TESFile* apFile);    // TESFullName::LoadFullNameChunk
extern void TESForm_LoadSoundTagComponent(TESForm* self, TESFile* apFile);              // TESForm::LoadSoundTagComponent
extern void BGSKeywordForm_Load(BGSKeywordForm* self, TESFile* apFile);       // BGSKeywordForm::Load
extern void BGSMod_Template_Items_Load(BGSMod::Template::Items* self, TESFile* apFile);                 // BGSMod::Template::Items::Load
extern bool TESFile_NextChunk(TESFile* self);                               // TESFile::NextChunk

struct UniqueNPCData {
    TESNPC* pNPC;
    unsigned iRefID;
    BGSLocation* pEditorLoc;
};
struct SpecialRefData {
    BGSLocationRefType* pType;
    unsigned RefData_iRefID;
    unsigned RefData_iParentSpaceID;
    unsigned uiCellKey;
};
struct UnloadedRefData {
    unsigned iRefID;
    unsigned iParentSpaceID;
    unsigned uiCellKey;
};
template <class T> inline void RemoveIndex(BSTArray<T, BSTArrayHeapAllocator>& entries, unsigned i)
{
    if (entries.size == 1) {
        if (entries.data)
            entries.size = 0;
    } else {
        entries.MoveItems(entries.data, i, i + 1, entries.size - i - 1, sizeof(T));
        --entries.size;
    }
}
template <class T> inline void AllocateSufficient(BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned auiNumToAdd)
{
    unsigned uiNewSize = arArray.size + auiNumToAdd;
    if (uiNewSize > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray);
        arArray.SetAllocSize(functor, arArray.capacity, uiNewSize, sizeof(T));
    }
}
extern bool TESFile_GetChunkDataStructArrayStream_UniqueNPCData(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);   // TESFile::GetChunkDataStructArrayStream<UniqueNPCData>
extern bool TESFile_GetChunkDataStructArrayStream_SpecialRefData(TESFile* self, SpecialRefData* apData, unsigned int auiCount);  // TESFile::GetChunkDataStructArrayStream<SpecialRefData>
extern unsigned int BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Add(BSTArray<UniqueNPCData, BSTArrayHeapAllocator>* self, const UniqueNPCData& aValue);   // BSTArray<UniqueNPCData, BSTArrayHeapAllocator>::Add
extern unsigned int BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(BSTArray<SpecialRefData, BSTArrayHeapAllocator>* self, const SpecialRefData& aValue);  // BSTArray<SpecialRefData, BSTArrayHeapAllocator>::Add
extern unsigned int BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>* self, const UnloadedRefData& aValue);  // BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::Add
extern void AllocateSufficient_UnloadedRefData_BSTArrayHeapAllocator(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray, unsigned int auiNumToAdd);  // AllocateSufficient<UnloadedRefData> (kept copy)

struct EnableParentEntry { unsigned refID, parentID; unsigned char flags; };
struct EnableParentData {
    EnableParentData() {}
    EnableParentData(const EnableParentData& rhs) : hParent(rhs.hParent), bInverse(rhs.bInverse) {}
    ObjectRefHandle hParent;
    unsigned char bInverse;
};
// The scatter table stores its entries pointer at +0x20.
template <class V> struct BSTHashMapUInt {
    unsigned traits;
    unsigned uiSize;
    unsigned uiFreeCount;
    unsigned uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    bool SetAt(void* apTable, unsigned auiHash, const unsigned& aKey, const V& aValue, NoOpPreviousValueFunctor& arFunctor);
    void Rehash();
    void Insert(const unsigned& aKey, const V& aValue)
    {
        unsigned hashRaw;
        BSCRC32_GenerateCRC_2(hashRaw, aKey, 0);
        const unsigned uiHash = hashRaw;
        NoOpPreviousValueFunctor functor;
        while (!SetAt(pEntries, uiHash, aKey, aValue, functor))
            Rehash();
    }
};
// SetAt and Rehash take the scatter table kernel as their first argument.

extern bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(BSTHashMapUInt<bool>* self, void* apTable, unsigned int auiHashValue, const unsigned& aKey,
                          const bool& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_bool(BSTHashMapUInt<bool>* self);
struct ParentEntry {
    unsigned Key;
    EnableParentData Value;
    ParentEntry* pNext;

    ParentEntry(ParentEntry* apNext, const unsigned& aKey, const EnableParentData& aValue)
        : Key(aKey), Value(aValue), pNext(apNext) {}
};
extern ParentEntry* BSTScatterTableKernel_GetNewEntry_EnableParentData(BSTHashMapUInt<EnableParentData>* self, ParentEntry* apTable);

// SetAt for the enable-parent map.
// The table argument points to the first entry and the kernel is passed first.
// @f4-second-body 0x140386890
bool BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(BSTHashMapUInt<EnableParentData>* self, ParentEntry* apTable, unsigned auiHashValue,
                   const unsigned& aKey, const EnableParentData& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    bool inserted = false;
    if (apTable) {
        ParentEntry* target = &apTable[auiHashValue & size_t(self->uiSize - 1)];
        if (!target->pNext) {
            new (target) ParentEntry(static_cast<ParentEntry*>(self->pSentinel), aKey, aValue);
            --self->uiFreeCount;
            inserted = true;
        } else {
            ParentEntry* iter = target;
            do {
                if (iter->Key == aKey) {
                    iter->Value.hParent = aValue.hParent;
                    iter->Value.bInverse = aValue.bInverse;
                    inserted = true;
                    break;
                }
                iter = iter->pNext;
            } while (iter != self->pSentinel);
            if (!inserted) {
                ParentEntry* fresh = BSTScatterTableKernel_GetNewEntry_EnableParentData(self, apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32_GenerateCRC_2(hash, target->Key, 0);
                    ParentEntry* home = &apTable[hash & size_t(self->uiSize - 1)];
                    if (target == home) {
                        new (fresh) ParentEntry(target->pNext, aKey, aValue);
                        target->pNext = fresh;
                    } else {
                        while (home->pNext != target)
                            home = home->pNext;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->pNext = fresh;
                        new (target) ParentEntry(static_cast<ParentEntry*>(self->pSentinel), aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
extern void BSTScatterTableBase_Rehash_EnableParentData(BSTHashMapUInt<EnableParentData>* self);
template <> inline bool BSTHashMapUInt<bool>::SetAt(void* apTable, unsigned auiHash, const unsigned& aKey, const bool& aValue,
                                                   NoOpPreviousValueFunctor& arFunctor)
{
    return BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(this, apTable, auiHash, aKey, aValue, arFunctor);
}
template <> inline void BSTHashMapUInt<bool>::Rehash() { BSTScatterTableBase_Rehash_uint_bool(this); }
template <> inline bool BSTHashMapUInt<EnableParentData>::SetAt(void* apTable, unsigned auiHash, const unsigned& aKey,
                                                               const EnableParentData& aValue, NoOpPreviousValueFunctor& arFunctor)
{
    return BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor(this, static_cast<ParentEntry*>(apTable), auiHash, aKey, aValue, arFunctor);
}
template <> inline void BSTHashMapUInt<EnableParentData>::Rehash() { BSTScatterTableBase_Rehash_EnableParentData(this); }
extern BSTHashMapUInt<bool> BGSLocation_InitDisableMap_at_8;
extern BSTHashMapUInt<EnableParentData> BGSLocation_EnableParentMap_at_8;

struct BSTSetUInt {
    char table[0x30];
};
// BSTScatterTableBase<unsigned, unsigned, BSTSetKeyValuePolicy>::SetAtImpl
extern bool BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTSetUInt* self, const unsigned int& aKey, const unsigned int& aValue);
struct OverrideData {
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> AddedDataA;
    char removed[0x8];
    BSTSetUInt RemovedData;
};
// OverrideData::OverrideData (declared from the call site, returns this)
extern OverrideData* OverrideData_ctor(void* self);

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    virtual bool Load(TESFile* apFile);
    // The initialization test reads bit 3 of the inherited form flags.
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned, BSTArrayHeapAllocator> NewUnloadedRefsA;
    char NewSpecialRefsA[0x18];
    QueuedPromoteLocationReferencesTask* spPromoteRefsTask;
    char PromotedRefsArray[0x18];
    volatile int iLoadedCount;
    unsigned uiFileOffset;
};

// src: PC_PDB_2019 0x14037dbc0
bool BGSLocation::Load(TESFile* apFile)
{
    MemoryContext loadContext(0x68);
    unsigned uitempint = 0;
    if (static_cast<unsigned char>(TESFile_GetTESForm(apFile)) != LCTN_ID)
        return false;
    if (IsInitialized() && TESForm_GetFile(this, -1)) {
        unsigned uiCount = UniqueNPCsA.size;
        for (unsigned i = 0; i < uiCount; ++i) {
            BGSLocation*& editor = static_cast<UniqueNPCData*>(UniqueNPCsA.data)[i].pEditorLoc;
            if (editor)
                editor = reinterpret_cast<BGSLocation*>(editor->iFormID);
        }
    }
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    if (apFile == TESForm_GetOwnerMaster(this))
        uiFileOffset = apFile->m_fileoffset;
    while (int chunk = TESFile_GetTESChunk(apFile)) {
        switch (chunk) {
        case 'DIDE': {
            MemoryContext editorContext(0x62);
            MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
            char* buf = static_cast<char*>(scrap.pPtr);
            TESFile_GetChunkData_uint(apFile, buf, apFile->m_actualChunkSize);
            SetFormEditorID(buf);
            break;
        }
        case 'LLUF':
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 'ZISK':
            BGSKeywordForm_Load(this, apFile);
            break;
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'DAMV':
            TESForm_LoadVMData(this, apFile);
            break;
        case 'LMBO':
        case 'ETBO':
        case 'TLBO':
            if (BGSMod::Template::Items* ptemplate = GetObjectTemplate())
                BGSMod_Template_Items_Load(ptemplate, apFile);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'MANP':
            uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pParentLoc = reinterpret_cast<BGSLocation*>(uitempint);
            break;
        case 'MANF':
            uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pUnreportedCrimeFaction = reinterpret_cast<TESFaction*>(uitempint);
            break;
        case '1MAN':
            uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            pMusicType = reinterpret_cast<BGSMusicType*>(uitempint);
            break;
        case 'MANM':
            uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            hWorldLocMarker.iBits = uitempint;
            break;
        case '0MAN':
            uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, 4);
            hHorseLocMarker.iBits = uitempint;
            break;
        case 'MANR':
            TESFile_GetChunkData_uint(apFile, &fWorldLocRadius, 4);
            break;
        case 'MANA':
            TESFile_GetChunkData_uint(apFile, &fActorFadeMult, 4);
            break;
        case 'NUCA':
        case 'NUCL': {
            auto& entries = UniqueNPCsA;
            unsigned uiCount = apFile->m_actualChunkSize / 12;
            UniqueNPCData* data = static_cast<UniqueNPCData*>(
                ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(UniqueNPCData), 8));
            TESFile_GetChunkDataStructArrayStream_UniqueNPCData(apFile, data, uiCount);
            AllocateSufficient(entries, uiCount);
            for (unsigned i = 0; i < uiCount; ++i) {
                uitempint = 0;
                uitempint = *reinterpret_cast<unsigned*>(&data[i].pNPC);
                if (uitempint) {
                    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
                    data[i].pNPC = dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(uitempint));
                }
                if (data[i].pNPC) {
                    TESForm_AddCompileIndex(data[i].iRefID, apFile);
                    BSTArray_UniqueNPCData_BSTArrayHeapAllocator_Add(&entries, data[i]);
                }
            }
            ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), data);
            break;
        }
        case 'NUCR': {
            unsigned uiBytes = apFile->m_actualChunkSize;
            unsigned uiCount = uiBytes >> 2;
            MemoryManager::AutoScrapBuffer scrap(uiBytes, 8);
            unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
            TESFile_GetChunkData_uint(apFile, buf, uiCount * 4);
            for (unsigned i = 0; i < uiCount; ++i) {
                TESForm_AddCompileIndex(buf[i], apFile);
                uitempint = 0;
                TESNPC* pNPC = reinterpret_cast<TESNPC*>(buf[i]);
                uitempint = *reinterpret_cast<unsigned*>(&pNPC);
                if (uitempint) {
                    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
                    pNPC = dynamic_cast<TESNPC*>(TESForm_GetFormByNumericID(uitempint));
                }
                if (pNPC) {
                    for (unsigned j = 0; j < UniqueNPCsA.size; ++j) {
                        if (static_cast<UniqueNPCData*>(UniqueNPCsA.data)[j].pNPC == pNPC) {
                            RemoveIndex(UniqueNPCsA, j);
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 'RSCA':
        case 'RSCL': {
            auto& entries = SpecialRefsA;
            unsigned uiCount = apFile->m_actualChunkSize >> 4;
            SpecialRefData* data = static_cast<SpecialRefData*>(
                ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(SpecialRefData), 8));
            TESFile_GetChunkDataStructArrayStream_SpecialRefData(apFile, data, uiCount);
            AllocateSufficient(entries, uiCount);
            for (unsigned i = 0; i < uiCount; ++i) {
                uitempint = 0;
                uitempint = *reinterpret_cast<unsigned*>(&data[i].pType);
                if (uitempint) {
                    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
                    data[i].pType = dynamic_cast<BGSLocationRefType*>(TESForm_GetFormByNumericID(uitempint));
                }
                if (data[i].pType) {
                    TESForm_AddCompileIndex(data[i].RefData_iParentSpaceID, apFile);
                    TESForm_AddCompileIndex(data[i].RefData_iRefID, apFile);
                    BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(&entries, data[i]);
                }
            }
            ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), data);
            break;
        }
        case 'RSCR': {
            unsigned uiBytes = apFile->m_actualChunkSize;
            unsigned uiCount = uiBytes >> 2;
            MemoryManager::AutoScrapBuffer scrap(uiBytes, 8);
            unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
            TESFile_GetChunkData_uint(apFile, buf, uiCount * 4);
            for (unsigned i = 0; i < uiCount; ++i) {
                TESForm_AddCompileIndex(buf[i], apFile);
                for (unsigned j = 0; j < SpecialRefsA.size; ++j) {
                    if (static_cast<SpecialRefData*>(SpecialRefsA.data)[j].RefData_iRefID == buf[i]) {
                        RemoveIndex(SpecialRefsA, j);
                        break;
                    }
                }
            }
            break;
        }
        case 'CECA':
        case 'CECL': {
            unsigned uiCount = apFile->m_actualChunkSize >> 2;
            if (uiCount > 1) {
                unsigned* buffer =
                    static_cast<unsigned*>(ScrapHeap_Allocate(MemoryManager_Instance().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
                TESFile_GetChunkData_uint(apFile, buffer, uiCount * 4);
                TESForm_AddCompileIndex(buffer[0], apFile);
                TESForm* pWorld = TESForm_GetFormByNumericID(buffer[0]);
                if (pWorld && pWorld->cFormType == WRLD_ID) {
                    for (unsigned i = 1; i < uiCount; ++i)
                        TESWorldSpace_SetLocationForCellKey(reinterpret_cast<TESWorldSpace*>(pWorld), buffer[i], this);
                }
                ScrapHeap_Deallocate(MemoryManager_Instance().GetThreadScrapHeap(), buffer);
            }
            break;
        }
        case 'CECR': {
            unsigned uiCount = apFile->m_actualChunkSize >> 2;
            if (uiCount > 1) {
                MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
                unsigned* buffer = static_cast<unsigned*>(scrap.pPtr);
                TESFile_GetChunkData_uint(apFile, buffer, uiCount * 4);
                TESForm_AddCompileIndex(buffer[0], apFile);
                TESForm* pWorld = TESForm_GetFormByNumericID(buffer[0]);
                if (pWorld && pWorld->cFormType == WRLD_ID) {
                    for (unsigned i = 1; i < uiCount; ++i)
                        TESWorldSpace_SetLocationForCellKey(reinterpret_cast<TESWorldSpace*>(pWorld), buffer[i], 0);
                }
            }
            break;
        }
        case 'DICA':
        case 'DICL': {
            unsigned uiCount = apFile->m_actualChunkSize >> 2;
            unsigned* buffer =
                static_cast<unsigned*>(ScrapHeap_Allocate(MemoryManager_Instance().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
            TESFile_GetChunkData_uint(apFile, buffer, uiCount * 4);
            if (uiCount > 0) {
                const bool disabled = true;
                for (unsigned i = 0; uiCount > i; ++i) {
                    unsigned uirefID = buffer[i];
                    TESForm_AddCompileIndex(uirefID, apFile);
                    BGSLocation_InitDisableMap_at_8.Insert(uirefID, disabled);
                }
            }
            ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), buffer);
            break;
        }
        case 'PECA':
        case 'PECL': {
            unsigned uiCount = static_cast<unsigned>(apFile->m_actualChunkSize / 12ui64);
            EnableParentEntry* buffer = static_cast<EnableParentEntry*>(
                ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * 12ui64, 8));
            TESFile_GetChunkData_uint(apFile, buffer, uiCount * 12);
            if (uiCount) {
                EnableParentEntry* current = buffer;
                for (unsigned i = 0; i < uiCount; ++i, ++current) {
                    EnableParentEntry& entry = buffer[i];
                    TESForm_AddCompileIndex(entry.refID, apFile);
                    TESForm_AddCompileIndex(entry.parentID, apFile);
                    TESForm* pParent = TESForm_GetFormByNumericID(current->parentID);
                    if (pParent && pParent->IsReference()) {
                        EnableParentData data;
                        ObjectRefHandle handle;
                        data.hParent = *TESObjectREFR_GetHandle(pParent->IsReference(), &handle);
                        data.bInverse = current->flags;
                        BGSLocation_EnableParentMap_at_8.Insert(current->refID, data);
                    }
                }
            }
            ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), buffer);
            break;
        }
        case 'RPCR': {
            if (!pOverrideData) {
                void* pMem = ::operator new(0x48);
                pOverrideData = pMem ? OverrideData_ctor(pMem) : 0;
            }
            OverrideData* pData = pOverrideData;
            unsigned uiCount = apFile->m_actualChunkSize >> 2;
            if (uiCount) {
                MemoryManager::AutoScrapBuffer scrap(uiCount * sizeof(unsigned), 8);
                unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
                TESFile_GetChunkData_uint(apFile, buf, uiCount * 4);
                for (unsigned i = 0; i < uiCount; ++i) {
                    TESForm_AddCompileIndex(buf[i], apFile);
                    BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&pData->RemovedData, buf[i], buf[i]);
                }
            }
            break;
        }
        case 'RPCA': {
            if (!pOverrideData) {
                void* pMem = ::operator new(0x48);
                pOverrideData = pMem ? OverrideData_ctor(pMem) : 0;
            }
            OverrideData* pData = pOverrideData;
            unsigned uiCount = static_cast<unsigned>(apFile->m_actualChunkSize / sizeof(UnloadedRefData));
            if (uiCount) {
                MemoryManager::AutoScrapBuffer scrap(uiCount * sizeof(UnloadedRefData), 8);
                UnloadedRefData* buf = static_cast<UnloadedRefData*>(scrap.pPtr);
                TESFile_GetChunkData_uint(apFile, buf, uiCount * sizeof(UnloadedRefData));
                AllocateSufficient_UnloadedRefData_BSTArrayHeapAllocator(pData->AddedDataA, uiCount);
                for (unsigned i = 0; i < uiCount; ++i) {
                    TESForm_AddCompileIndex(buf[i].iRefID, apFile);
                    TESForm_AddCompileIndex(buf[i].iParentSpaceID, apFile);
                    BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add(&pData->AddedDataA, buf[i]);
                }
            }
            break;
        }
        }
        if (!TESFile_NextChunk(apFile))
            break;
    }
    return true;
}
