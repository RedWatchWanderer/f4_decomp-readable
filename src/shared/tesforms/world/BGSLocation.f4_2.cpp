// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <new>

// @f4 0x14037f3d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSLocation_LoadPersistentRefChunk {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

class TESFile {
  public:
    char fileState[0x2b8];
    unsigned uiChunkSize;
};
class TESFullName : public BaseFormComponent {
  public:
    void *strFullName;
};
class BGSKeywordForm : public BaseFormComponent {
  public:
    char keywordData[0x18];
};
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
struct SpecialRefData;
struct UniqueNPCData;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct UnloadedRefData {
    unsigned uiRefID, uiParentSpaceID, uiCellKey;
};
typedef BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefArray;
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor;
// Only the address of the removed ID set is passed to the membership test.
struct RemovedRefs {};
struct OverrideData {
    RefArray AddedDataA;
    RemovedRefs RemovedDataSet;
};
extern void *ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap *, size_t, size_t);
extern void ScrapHeap_Deallocate(ScrapHeap *, void *);
extern TESFile *TESForm_GetFile(const TESForm *, int);
extern TESFile *TESFile_GetThreadSafeFile(TESFile *, unsigned);
extern bool TESFile_FindForm(TESFile *, TESForm *);
extern CHUNK_ID TESFile_GetTESChunk(TESFile *);
extern bool TESFile_NextChunk(TESFile *);
extern bool TESFile_GetChunkData_void_u_int(TESFile *, void *, unsigned);
// SetSize takes the output array as its receiver and the chunk record count.
extern bool BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize(RefArray *, unsigned);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
// GetIsElement takes the set following AddedDataA and a reference to the adjusted ID.
extern bool BSTSetBase_GetIsElement_u_int(const RemovedRefs *, const unsigned &);

static inline unsigned GetSize(const BSTArrayBase &a) {
    return a.size;
}
static inline void Reserve(RefArray &array, unsigned count) {
    if (count > array.QAllocSize())
        array.SetAllocSize(Functor(&array), array.QAllocSize(), count, sizeof(UnloadedRefData));
}
static inline void Append(RefArray &array, const UnloadedRefData *entries, unsigned sourceIndex) {
    unsigned i = array.AddUninitialized(Functor(&array), array.QAllocSize(), sizeof(UnloadedRefData));
    if (i != ~0u)
        new (&static_cast<UnloadedRefData *>(array.data)[i]) UnloadedRefData(entries[sourceIndex]);
}

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
  public:
    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData *pOverrideData;
    bool LoadPersistentRefChunk(RefArray &aOutArray);
};

// src: PC_PDB_2019 0x14037f3d0
bool BGSLocation::LoadPersistentRefChunk(RefArray &aOutArray) {
    MemoryContext context(0x68);
    if (aOutArray.data) {
        aOutArray.Deallocate();
        aOutArray.size = 0;
    }
    TESFile *file = TESForm_GetFile(this, 0);
    if (file && (file = TESFile_GetThreadSafeFile(file, 65536)) && TESFile_FindForm(file, this)) {
        for (CHUNK_ID chunk = TESFile_GetTESChunk(file); chunk; chunk = TESFile_GetTESChunk(file)) {
            if (chunk == 'RPCL') {
                unsigned count = file->uiChunkSize / sizeof(UnloadedRefData);
                if (count) {
                    UnloadedRefData *records = static_cast<UnloadedRefData *>(ScrapHeap_Allocate_u_int64_u_int64(
                        MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(UnloadedRefData), 8));
                    TESFile_GetChunkData_void_u_int(file, records, count * sizeof(UnloadedRefData));
                    BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize(&aOutArray, count);
                    RemovedRefs *removed = 0;
                    if (pOverrideData)
                        removed = &pOverrideData->RemovedDataSet;
                    for (unsigned i = 0; i < count; ++i) {
                        UnloadedRefData &entry = records[i];
                        TESForm_AddCompileIndex(entry.uiRefID, file);
                        TESForm_AddCompileIndex(entry.uiParentSpaceID, file);
                        if (!removed || !BSTSetBase_GetIsElement_u_int(removed, entry.uiRefID)) {
                            UnloadedRefData &dest = static_cast<UnloadedRefData *>(aOutArray.data)[i];
                            dest.uiRefID = records[i].uiRefID;
                            dest.uiParentSpaceID = records[i].uiParentSpaceID;
                            dest.uiCellKey = records[i].uiCellKey;
                        }
                    }
                    ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), records);
                }
            }
            if (!TESFile_NextChunk(file))
                break;
        }
    }
    if (pOverrideData) {
        Reserve(aOutArray, aOutArray.size + GetSize(pOverrideData->AddedDataA));
        for (unsigned i = 0; i < pOverrideData->AddedDataA.size; ++i)
            Append(aOutArray, static_cast<UnloadedRefData *>(pOverrideData->AddedDataA.data), i);
    }
    return GetSize(aOutArray) != 0;
}
}   // namespace ns_BGSLocation_LoadPersistentRefChunk
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
