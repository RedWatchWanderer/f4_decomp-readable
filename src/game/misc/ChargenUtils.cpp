// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTEventSource.h"
#include <stddef.h>
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Collector.h"
#include "shared/Container.h"
#include "shared/CountedList.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/Interface.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SlotBlock.h"
#include "shared/SortedRange.h"
#include "shared/TableEntry.h"
#include "shared/VolInt.h"
#include "shared/Part.h"
#include "SEX.h"
#include "Actor.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTEventSink.h"
#include "shared/FixedStr.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "fields/BGSChargenUtils.h"
#include "types/BGSColorForm.h"
#include "types/BGSHeadPart.h"
#include "types/BSFaceGenNiNode.h"
#include "AIProcess.h"
#include "types/BGSListForm.h"
#include "types/BGSChargenUtils.h"
#include "enums/BGSCharacterMorph.h"
#include "enums/BSContainer.h"
#include "types/TESNPC.h"
#include "enums/BGSCharacterTint.h"
#include "enums/BGSCharacterTint_EntryType.h"
#include "types/BSSafeSleep.h"
#include "layout/BGSChargenUtils.h"
#include "layout/BGSChargenUtils_UndoData.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTArray_BSTArray_Entry.h"
#include "layout/BSTArray_Group.h"

template <class L, class R> struct ArrayEqualFunctor;
namespace BGSCharacterTint { namespace Template { class Group; } }

// @f4 0x140caaed0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChargenUtils_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ChargenUtils_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_ChargenUtils_lambda_3917b636_operator_call

// @f4 0x140caaf20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChargenUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ChargenUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ChargenUtils_lambda_4b841932_operator_call

// @f4 0x140caaf70  game/misc/ChargenUtils.cpp:86
namespace ns_BGSChargenUtils_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct EditArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  EditArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct EditEventLock {
  volatile BSSpinLock lock;
  EditEventLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
struct EditEventSource {
  EditEventLock lock;
  EditArray sinks, pendingRegistrations, pendingRemovals;
  bool notifying;
  EditEventSource() : notifying(false) {}
};
struct EditMap {
  unsigned long long storageState;
  unsigned state, capacity, freeCount, lastFree;
  const char *sentinel;
  void *allocator;
  void *entries;
  EditMap(const char *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct AppearanceGroup {
  unsigned kind, index, flags, selected;
  float parameters[6];
  BSTArrayHeapAllocator optionStorage;
  BSTArrayBase optionCount;
  struct {
    unsigned long long storageState;
    unsigned state, capacity, freeCount, lastFree;
    const char *sentinel;
    void *allocator;
    void *entries;
  } lookup;
  void BGSChargenUtils_UndoData_ctor();
  AppearanceGroup() { BGSChargenUtils_UndoData_ctor(); }
};
struct TESNPC;
extern TESNPC *TESDataHandler_CreateFormOfType(unsigned type);
extern void TESForm_SetTemporary(TESNPC *);
extern const char BSTScatterTableKernel_deadbeef_BGSChargenUtils, BSTScatterTableKernel_deadbeef, BSTScatterTableKernel_deadbeef_uint_int, BSTScatterTableKernel_deadbeef_BGSCharacterMorph_Group,
    BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Group;
extern const char BSTScatterTableKernel_deadbeef_BGSHeadPart, BSTScatterTableKernel_deadbeef_LooksMenuEvent, BSTScatterTableKernel_deadbeef_Preset, BSTScatterTableKernel_deadbeef_BSFixedString_float;

// src: reasoned from the two appearance-editing sessions allocated by
// LooksMenu.
struct BGSChargenUtils : EditEventSource {
  void *rTargetActor;
  TESNPC *pTargetNPC;
  TESNPC *pCacheNPC;
  TESNPC *previous;
  EditArray HairColorsA;
  void *pComplexionsA;
  EditArray HeadPartsA[10];
  EditMap FacialBoneRegionAxisRemapping, TextureValueToFacialBoneRegionMap, SliderAxisMapping, RegionIDToMorphGroupMap, RegionIDToTintGroupMap, HeadPartTypeToRegionIDMap, RegionIDToEventTypeMap;
  EditArray MorphGroupsA;
  EditMap MorphPresets;
  EditArray FacePartCustomizationGroupsA, FacePartCustomizationGroupEntriesA;
  void *pSkinToneCustomizationPalette;
  EditArray FaceExtraGroupsA, FaceExtraEntriesA;
  int uiTempFaceExtra;
  AppearanceGroup kUndoData, kSaveData, DetailUndoData;
  EditMap MorphSliderDeltas;
  void *currentEdit;
  bool bNeedsFullUpdate, bPlayableOnly;
  void *undo;
  void *redo;
  void *editing;
  void *saved;
  void *spCustomizationData;
  BGSChargenUtils(void *actor, bool editable);
};
BGSChargenUtils::BGSChargenUtils(void *arTargetActor, bool abPlayableOnly)
    : rTargetActor(arTargetActor), pTargetNPC(0), pCacheNPC(0), previous(0),
      FacialBoneRegionAxisRemapping(&BSTScatterTableKernel_deadbeef_BGSChargenUtils), TextureValueToFacialBoneRegionMap(&BSTScatterTableKernel_deadbeef), SliderAxisMapping(&BSTScatterTableKernel_deadbeef_uint_int),
      RegionIDToMorphGroupMap(&BSTScatterTableKernel_deadbeef_BGSCharacterMorph_Group), RegionIDToTintGroupMap(&BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Group), HeadPartTypeToRegionIDMap(&BSTScatterTableKernel_deadbeef_BGSHeadPart),
      RegionIDToEventTypeMap(&BSTScatterTableKernel_deadbeef_LooksMenuEvent), MorphPresets(&BSTScatterTableKernel_deadbeef_Preset), pSkinToneCustomizationPalette(0),
      uiTempFaceExtra(-1), MorphSliderDeltas(&BSTScatterTableKernel_deadbeef_BSFixedString_float), currentEdit(0), bNeedsFullUpdate(false),
      bPlayableOnly(abPlayableOnly), undo(0), redo(0), editing(0), saved(0), spCustomizationData(0) {
  pCacheNPC = TESDataHandler_CreateFormOfType(NPC__ID);
  TESForm_SetTemporary(pCacheNPC);
}
}   // namespace ns_BGSChargenUtils_ctor

// @f4 0x140cab290  game/misc/ChargenUtils.cpp:93
namespace ns_BGSChargenUtils_dtor {

// src: PC_PDB_2019 0x140cab290

namespace {
class DeletableView { public: virtual ~DeletableView(); };
class FaceGenView { public: long uiRefCount; };
struct EntryQueueView { void* a; void* pHead; void* ppTail; };
struct EntryDBView {
    char pad[0x22700];
    EntryQueueView kReleaseQueues[64];
    // Q14: the cursor is advanced by the streaming worker, so it is read volatile
    volatile unsigned int uiQueueIndex;
};
}

// BSTArrayHeapAllocator (data +0, capacity +8) followed by BSTArrayBase (size at +0x10).
struct BSTArrayCompact {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct BSTEventSourceView {
    BSSpinLock kLock;
    BSTArrayCompact kSinks;
    BSTArrayCompact kPendingRegisters;
    BSTArrayCompact kPendingUnregisters;
    bool bNotifying;
    char padEventSource[0x68 - (0x8 + 3 * 0x18 + 1)];
};

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern EntryDBView* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    void MemoryManager_UpdateInitState(char*, unsigned int*) throw();
    void MemoryManager_Deallocate(char*, void*, bool) throw();
    void BSTArrayBase_dtor(void*) throw();
    void BSTArrayHeapAllocator_Deallocate(void*) throw();
    void BSTArrayHeapAllocator_dtor(void*) throw();
    void BGSChargenUtils_ClearMetadata(void*) throw();
    void BSFaceGenUtils_FaceGenData_dtor(void*) throw();
    bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*) throw();
    void BSResource_EntryQueue_Push_NiTexture(EntryQueueView*, void*) throw();

    void BSTScatterTableBase_dtor_BSFixedString_float(void*) throw();
    void BSTScatterTableBase_dtor_uint_float(void*) throw();
    void BGSCharacterTint_Entries_Clear(void*) throw();
    void BSTScatterTableBase_dtor_Preset(void*) throw();
    void BSTScatterTableBase_dtor_LooksMenuEvent(void*) throw();
    void BSTScatterTableBase_dtor_HeadPartType(void*) throw();
    void BSTScatterTableBase_dtor_BGSCharacterTint_Template_Group(void*) throw();
    void BSTScatterTableBase_dtor_BGSCharacterMorph_Group(void*) throw();
    void BSTScatterTableBase_dtor_uint_int(void*) throw();
    void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*) throw();
    void BSTScatterTableBase_dtor_BGSChargenUtils(void*) throw();
    void BSTEventSource_ChargenCharacterUpdateEvent_dtor(void*) throw();
}

static inline void DestroyArray(BSTArrayCompact* p, unsigned int zero) {
    if (p->allocator.data) {
        BSTArrayHeapAllocator_Deallocate(p);
        p->base.size = zero;
    }
    BSTArrayBase_dtor(&p->base);
    BSTArrayHeapAllocator_dtor(&p->allocator);
}

class BGSChargenUtils {
public:
    // src: PC_PDB_2019 0x140cab290
    ~BGSChargenUtils() throw();
private:
    BSTEventSourceView kEventSource;
    DeletableView* pCacheNPC;
    char rest[0x540 - 0x70];
    FaceGenView* spCustomizationData_pPtr;
    char tail[0x1352 - 0x548];
};

BGSChargenUtils::~BGSChargenUtils() throw()
{
    char* base = (char*)this;
    if (pCacheNPC)
        delete pCacheNPC;
    BGSChargenUtils_ClearMetadata(this);

    void** pSlot = (void**)&spCustomizationData_pPtr;
    FaceGenView* pFace = *(FaceGenView**)pSlot;
    if (pFace) {
        if (_InterlockedDecrement(&pFace->uiRefCount) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(pFace);
            MemoryManager& mm = *(MemoryManager*)MemoryManager_Instance_cbuffer;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)&mm, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate((char*)&mm, pFace, false);
        }
    }

    for (int i = 3; i >= 0; --i) {
        void* pEntry = *--pSlot;
        if (pEntry) {
            EntryDBView* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                unsigned int step = db->uiQueueIndex + 0x3f;
                BSResource_EntryQueue_Push_NiTexture(&db->kReleaseQueues[(unsigned __int64)step & 0x3f], pEntry);
            }
        }
    }

    BSTScatterTableBase_dtor_BSFixedString_float(base + 0x4e8);
    BSTScatterTableBase_dtor_uint_float(base + 0x4b8);
    unsigned int zero = 0;
    BGSCharacterTint_Entries_Clear(base + 0x498); DestroyArray((BSTArrayCompact*)(base + 0x498), zero);
    BSTScatterTableBase_dtor_uint_float(base + 0x448);
    BGSCharacterTint_Entries_Clear(base + 0x428); DestroyArray((BSTArrayCompact*)(base + 0x428), zero);
    BSTScatterTableBase_dtor_uint_float(base + 0x3d8);
    BGSCharacterTint_Entries_Clear(base + 0x3b8); DestroyArray((BSTArrayCompact*)(base + 0x3b8), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x370), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x358), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x338), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x320), zero);
    BSTScatterTableBase_dtor_Preset(base + 0x2f8);
    DestroyArray((BSTArrayCompact*)(base + 0x2d8), zero);
    BSTScatterTableBase_dtor_LooksMenuEvent(base + 0x2b0);
    BSTScatterTableBase_dtor_HeadPartType(base + 0x280);
    BSTScatterTableBase_dtor_BGSCharacterTint_Template_Group(base + 0x250);
    BSTScatterTableBase_dtor_BGSCharacterMorph_Group(base + 0x220);
    BSTScatterTableBase_dtor_uint_int(base + 0x1f0);
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(base + 0x1c0);
    BSTScatterTableBase_dtor_BGSChargenUtils(base + 0x190);

    BSTArrayCompact* pArray = (BSTArrayCompact*)(base + 0x188);
    for (int i = 9; i >= 0; --i) {
        pArray = (BSTArrayCompact*)((char*)pArray - 0x18);
        DestroyArray(pArray, zero);
    }
    DestroyArray((BSTArrayCompact*)(base + 0x78), zero);
    BSTEventSource_ChargenCharacterUpdateEvent_dtor(this);
}
}   // namespace ns_BGSChargenUtils_dtor

// @f4 0x140cac810  game/misc/ChargenUtils.cpp:1977
namespace ns_BGSChargenUtils_PreLoadAllPresetTextures {
void BSFaceGenManager_PreLoadPresetsTextures(char*, char*, char*, char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void BGSChargenUtils_PreLoadAllPresetTextures(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x510));
    char* value2 = *reinterpret_cast<char**>((self + 0x70));
    char* value3 = *reinterpret_cast<char**>((self + 0x60));
    char* value4 = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
    BSFaceGenManager_PreLoadPresetsTextures(value4, (self + 0x540), value3, value2, value1);
}
}   // namespace ns_BGSChargenUtils_PreLoadAllPresetTextures

// @f4 0x140cac850  game/misc/ChargenUtils.cpp:1983
namespace ns_BGSChargenUtils_UnloadAllPresetTextures {
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void BSFaceGenManager_UnloadPresetsTextures(void*);

void BGSChargenUtils_UnloadAllPresetTextures()
{
    BSFaceGenManager_UnloadPresetsTextures(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
}
}   // namespace ns_BGSChargenUtils_UnloadAllPresetTextures

// @f4 0x140cacc20  game/misc/ChargenUtils.cpp:146
namespace ns_BGSChargenUtils_RandomizeAll {
extern "C" void BGSChargenUtils_RandomizeHead(void* self);
extern "C" float BSRandom_FloatNeg1To1();
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t a, float b);
extern "C" void BGSChargenUtils_RandomizeFacialBoneRegions(void* self);

class TESNPC;

extern "C" void BGSChargenUtils_RandomizeAll(BGSChargenUtils* self)
{
    BGSChargenUtils_RandomizeHead(self);
    uint32_t i = 0;
    do {
        float f = BSRandom_FloatNeg1To1();
        void* p = self->pTargetNPC;
        TESNPC_SetBodyMorphRegionValue(p, i, f);
        void* p2 = self->pTargetNPC;
        reinterpret_cast< ::TESNPC*>(p2)->AddChange(0x4000);
        ++i;
        self->bNeedsBodyUpdate = 1;
    } while (i < 5);

    void* p3 = self->pTargetNPC;
    reinterpret_cast< ::TESNPC*>(p3)->AddChange(0x4000);

    BGSChargenUtils_RandomizeFacialBoneRegions(self);

    void* p4 = self->pTargetNPC;
    reinterpret_cast< ::TESNPC*>(p4)->AddChange(0x800);

    void* p5 = self->pTargetNPC;
    reinterpret_cast< ::TESNPC*>(p5)->AddChange(0x4000);
}
}   // namespace ns_BGSChargenUtils_RandomizeAll

// @f4 0x140caccb0  game/misc/ChargenUtils.cpp:156
namespace ns_BGSChargenUtils_ResetAll {
extern "C" void BGSChargenUtils_ResetHead(void* self);
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t index, float value);
extern "C" void BGSChargenUtils_ResetFacialBoneRegions(void* self);

class TESNPC;

extern "C" void BGSChargenUtils_ResetAll(BGSChargenUtils* self)
{
    BGSChargenUtils_ResetHead(self);
    uint32_t i = 0;
    do {
        void* p = self->pTargetNPC;
        TESNPC_SetBodyMorphRegionValue(p, i, 0.0f);
        void* q = self->pTargetNPC;
        reinterpret_cast< ::TESNPC*>(q)->AddChange(0x4000);
        ++i;
        self->bNeedsBodyUpdate = 1;
    } while (i < 5);
    BGSChargenUtils_ResetFacialBoneRegions(self);
    void* r = self->pTargetNPC;
    reinterpret_cast< ::TESNPC*>(r)->AddChange(0x800);
    void* s = self->pTargetNPC;
    reinterpret_cast< ::TESNPC*>(s)->AddChange(0x4000);
}
}   // namespace ns_BGSChargenUtils_ResetAll

// @f4 0x140cacd40  game/misc/ChargenUtils.cpp:211
namespace ns_BGSChargenUtils_CopyFromCharacterPreset {
extern "C" bool CopyNPCFaceDataToActor(void* object, void* entry);

struct BSTArray_TESNPC_ptr
{
    void** pBuffer;
    uint8_t unknown008[8];
    uint32_t iSize;
};

struct BGSChargenUtils
{
    uint8_t unknown000[0x58];
    void* rTargetActor;
    uint8_t unknown060[0x10];
    BSTArray_TESNPC_ptr* pCharacterPresetsA;
    uint8_t unknown078[0x498];
    uint32_t uiLastCharacterPreset;
    uint8_t unknown514[4];
    uint8_t bNeedsFullUpdate;
    void CopyFromCharacterPreset(uint32_t index);
};

struct Global
{
    uint8_t unknown000[0x349c];
    uint32_t field349c;
};

extern "C" Global* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

void BGSChargenUtils::CopyFromCharacterPreset(uint32_t auiIndex)
{
    BSTArray_TESNPC_ptr* list = pCharacterPresetsA;
    int result;
    if (list != NULL && auiIndex < list->iSize)
    {
        void* entry = list->pBuffer[auiIndex];
        if (entry != NULL && CopyNPCFaceDataToActor(rTargetActor, entry))
            result = 1;
        else
            result = 0;
    }
    else
        result = 0;

    uiLastCharacterPreset = auiIndex;
    bNeedsFullUpdate = (uint8_t)result;
    BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->field349c = auiIndex;
}
}   // namespace ns_BGSChargenUtils_CopyFromCharacterPreset

// @f4 0x140cacdb0  game/misc/ChargenUtils.cpp:221
namespace ns_BGSChargenUtils_CopyToActor {
class TESNPC;
struct BGSChargenUtils {
    char m_pad_0[0x60];
    TESNPC* pTargetNPC;
    void CopyToActor(unsigned __int64 a);
};

extern "C" void CopyNPCFaceDataToActor(unsigned __int64, void*);
void BGSChargenUtils::CopyToActor(unsigned __int64 arCopyTo) { CopyNPCFaceDataToActor(arCopyTo, pTargetNPC); }
}   // namespace ns_BGSChargenUtils_CopyToActor

// @f4 0x140cacdd0  game/misc/ChargenUtils.cpp:229
namespace ns_BGSChargenUtils_CopyToNPC {
uint64_t TESNPC_CopyMorphAndHeadDataFromNPC(uint64_t, uint64_t);
uint64_t Actor_GetNPC(uint64_t);
uint64_t PlayerCharacter_FreeTintingData(uint64_t, uint64_t);
uint64_t BGSCharacterTint_Entries_CopyFrom(uint64_t, uint64_t);

extern uint64_t pPlayer;

void BGSChargenUtils_CopyToNPC(BGSChargenUtils* self, uint64_t arCopyTo)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pTargetNPC);
    if (!(value1 == 0)) {
        TESNPC_CopyMorphAndHeadDataFromNPC(arCopyTo, value1);
        const uint64_t value3 = pPlayer;
        const uint64_t callResult2 = Actor_GetNPC(value3);
        if (!(arCopyTo != callResult2)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arCopyTo + 0x300);
            const uint64_t value6 = pPlayer;
            if (!(value5 == 0)) {
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0xd00);
                BGSCharacterTint_Entries_CopyFrom(value7, value5);
                return;
            }
            PlayerCharacter_FreeTintingData(value6, value5);
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_BGSChargenUtils_CopyToNPC

// @f4 0x140cace40  game/misc/ChargenUtils.cpp:249
namespace ns_BGSChargenUtils_GetWeight {

struct TESNPC {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t PreviewTransform_pTransform;  // 58
    uint64_t SoundTagComponent;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pDeathItem;  // 88
    uint64_t pVoiceType;  // 90
    uint64_t pBaseTemplateForm;  // 98
    uint64_t ppTemplateFormA;  // A0
    uint64_t pLegendChance;  // A8
    uint64_t pLegendTemplate;  // B0
    uint64_t FactionsA_pBuffer;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t pContainerObjectsA;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t pSpellData;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t AIPackList_listPackages_m_item;  // 110
    uint64_t AIPackList_listPackages_m_pkNext;  // 118
    uint64_t unk120;  // 120
    uint64_t strFullName;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t pData;  // 140
    uint64_t unk148;  // 148
    uint64_t pFormSkin;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t pKeywordsA;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t spAttackDataMap;  // 180
    uint64_t unk188;  // 188
    uint64_t pPerksA;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t pProperties;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t pFormRace;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t pSpectatorOverRidePackList;  // 1C8
    uint64_t pObserveCorpseOverRidePackList;  // 1D0
    uint64_t pGuardWarnOverRidePackList;  // 1D8
    uint64_t pEnterCombatOverRidePackList;  // 1E0
    uint64_t pFollowerCommandPackList;  // 1E8
    uint64_t pElevatorOverRidePackList;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t pForcedType;  // 200
    uint64_t unk208;  // 208
    uint64_t pTerminal;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t AttachParents_pArray;  // 228
    uint64_t unk230;  // 230
    uint64_t data;  // 238
    uint64_t pCl;  // 240
    uint64_t pHeadRelatedData;  // 248
    uint64_t pGiftFilter;  // 250
    uint64_t pCombatStyle;  // 258
    uint64_t unk260;  // 260
    uint64_t pOriginalRace;  // 268
    uint64_t pFaceNPC;  // 270
    Part part;  // 278
};

struct BGSChargenUtils {
    uint64_t mLock;  // 00
    uint64_t pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t rTargetActor;  // 58
    TESNPC* pTargetNPC;  // 60

    Part* BGSChargenUtils_GetWeight();
};

Part* BGSChargenUtils::BGSChargenUtils_GetWeight()
{
    return &pTargetNPC->part;
}
}   // namespace ns_BGSChargenUtils_GetWeight

// @f4 0x140cace60  game/misc/ChargenUtils.cpp:240
namespace ns_BGSChargenUtils_SetWeight {
void TESNPC_SetMorphWeight(char*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void BGSChargenUtils_SetWeight(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x60));
    TESNPC_SetMorphWeight(value1);
    char* value3 = *reinterpret_cast<char**>((self + 0x60));
    reinterpret_cast<TESNPC*>(value3)->AddChange(0x4000);
    *((self + 0x516)) = 0x1;
}
}   // namespace ns_BGSChargenUtils_SetWeight

// @f4 0x140cad360  game/misc/ChargenUtils.cpp:494
namespace ns_BGSChargenUtils_GetBodyMorphRegionValue {
// BGSChargenUtils_GetBodyMorphRegionValue: passes the call on to the object held at +0x60.
// src: reasoned (name unknown)
struct TESNPC {
    uint64_t unk00;  // 00

    void TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph();
};

struct BGSChargenUtils {
    uint64_t mLock;  // 00
    uint64_t pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t rTargetActor;  // 58
    TESNPC* inner;  // 60

    void BGSChargenUtils_GetBodyMorphRegionValue();
};

void BGSChargenUtils::BGSChargenUtils_GetBodyMorphRegionValue()
{
    inner->TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph();
}
}   // namespace ns_BGSChargenUtils_GetBodyMorphRegionValue

// @f4 0x140cad370  game/misc/ChargenUtils.cpp:502
struct ControlledObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual bool AddChange(uint32_t a_flags);  // 68

	void TESNPC_SetBodyMorphRegionValue();
};

// src: reasoned - prepares the controlled object, sets its 0x4000 flag and marks the owner.
struct ControlOwner
{
	void BGSChargenUtils_SetBodyMorphRegionValue();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	ControlledObject* object;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint32_t unk510;  // 510
	uint16_t unk514;  // 514
	bool     marked;  // 516
};

void ControlOwner::BGSChargenUtils_SetBodyMorphRegionValue()
{
	object->TESNPC_SetBodyMorphRegionValue();
	object->AddChange(0x4000);
	marked = true;
}

// @f4 0x140cad3b0  game/misc/ChargenUtils.cpp:510
namespace ns_BGSChargenUtils_ResetBodyMorphRegions {
struct BGSChargenUtils;
class TESNPC;

struct BGSChargenUtils
{
	char pad00[0x60];
	TESNPC* pTargetNPC;
	char pad68[0x4ae];
	unsigned char bNeedsBodyUpdate;
    void ResetBodyMorphRegions();
};

class TESNPC
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
};

void TESNPC_SetBodyMorphRegionValue(TESNPC*, unsigned int, float);

void BGSChargenUtils::ResetBodyMorphRegions()
{
	unsigned int i;
	i = 0;
	do
	{
	TESNPC_SetBodyMorphRegionValue(pTargetNPC, i, 0.0f);
	pTargetNPC->AddChange(0x4000);
	bNeedsBodyUpdate = 1;
	i = i + 1;
	} while ((i) < 5);
}
}   // namespace ns_BGSChargenUtils_ResetBodyMorphRegions

// @f4 0x140cad400  game/misc/ChargenUtils.cpp:517
namespace ns_BGSChargenUtils_RandomizeBodyMorphRegions {
extern "C" float BSRandom_FloatNeg1To1();
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t index, float value);

class TESNPC;
struct BGSChargenUtils {
    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint8_t unk68[0x516 - 0x68];
    uint8_t bNeedsBodyUpdate;
};

extern "C" void BGSChargenUtils_RandomizeBodyMorphRegions(BGSChargenUtils* self)
{
    uint32_t i = 0;
    do {
        float value = BSRandom_FloatNeg1To1();
        void* p = self->pTargetNPC;
        TESNPC_SetBodyMorphRegionValue(p, i, value);
        void* p2 = self->pTargetNPC;
        void** vtbl = *reinterpret_cast<void***>(p2);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x68 / 8]);
        fn(p2, 0x4000);
        ++i;
        self->bNeedsBodyUpdate = 1;
    } while (i < 5);
    void* p3 = self->pTargetNPC;
    void** vtbl2 = *reinterpret_cast<void***>(p3);
    typedef void (*Fn2)(void*, uint32_t);
    Fn2 fn2 = reinterpret_cast<Fn2>(vtbl2[0x68 / 8]);
    fn2(p3, 0x4000);
}
}   // namespace ns_BGSChargenUtils_RandomizeBodyMorphRegions

// @f4 0x140cad460  game/misc/ChargenUtils.cpp:319
namespace ns_BGSChargenUtils_GetHairColorDefaultIndex {
extern "C" int TESActorBase_GetSex(void* self);

class TESNPC;
struct BGSChargenUtils {
    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint8_t unk68[0x10];
    void** HairColorsA_pBuffer;
    uint8_t unk80[8];
    uint32_t HairColorsA_iSize;
};

extern "C" uint32_t BGSChargenUtils_GetHairColorDefaultIndex(const BGSChargenUtils* self)
{
    void* npc = self->pTargetNPC;
    void* rbx = *reinterpret_cast<void**>(static_cast<uint8_t*>(npc) + 0x1b8);
    int sex = TESActorBase_GetSex(npc);
    void* r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + static_cast<int64_t>(sex) * 8 + 0x698);
    if (r9 != nullptr) {
        r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(r9) + 0x28);
    } else {
        r9 = nullptr;
    }
    uint32_t r10d = self->HairColorsA_iSize;
    uint32_t eax = 0xFFFFFFFF;
    if (r10d != 0) {
        uint32_t edx = 0;
        uint64_t index = 0;
        do {
            if (eax != 0xFFFFFFFF) {
                break;
            }
            void** rcx = self->HairColorsA_pBuffer;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + index) == r9) {
                eax = edx;
            }
            ++edx;
            index += 8;
        } while (edx < r10d);
    }
    return eax;
}
}   // namespace ns_BGSChargenUtils_GetHairColorDefaultIndex

// @f4 0x140cad4e0  game/misc/ChargenUtils.cpp:326
namespace ns_BGSChargenUtils_GetHairColorIndex {
class BGSColorForm;
class TESNPC
{
public:
    const BGSColorForm* GetHairColor() const;   // src: PC_PDB_2019 0x1405b5040
};

class BGSChargenUtils
{
public:
    unsigned int GetHairColorIndex() const;

    char pad00[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad68[0x10];
    BGSColorForm** HairColorsA_pBuffer;      // 0x78
    uint32_t HairColorsA_iAllocSize;        // 0x80
    uint32_t pad84;
    uint32_t HairColorsA_iSize;            // 0x88
};

// src: PC_PDB_2019 0x140cad4e0
unsigned int BGSChargenUtils::GetHairColorIndex() const
{
    const BGSColorForm* color = pTargetNPC->GetHairColor();
    if (color)
    {
        unsigned int result = 0xffffffff;
        for (unsigned int i = 0; i < HairColorsA_iSize && result == 0xffffffff; ++i)
        {
            if (HairColorsA_pBuffer[i] == color)
                result = i;
        }
        return result;
    }
    return 0xffffffff;
}
}   // namespace ns_BGSChargenUtils_GetHairColorIndex

// @f4 0x140cad540  game/misc/ChargenUtils.cpp:334
namespace ns_BGSChargenUtils_SetHairColor {
struct BGSColorForm; // src: PDB 1.10.155

// TESNPC virtual order // src: PDB 1.10.155
class TESNPC
{
public:
    virtual void dtr_BaseFormComponent() = 0;
    virtual unsigned int GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESNPC*) = 0;
    virtual void CopyComponent(void*, TESNPC*) = 0;
    virtual void CopyComponent_2(void*) = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual bool Load(void*) = 0;
    virtual bool LoadPartial(void*) = 0;
    virtual bool LoadEdit(void*) = 0;
    virtual TESNPC* CreateDuplicateForm(bool, void*) = 0;
    virtual void AddChange(unsigned int flags) = 0; // slot 13, vtable +0x68 // src: PDB 1.10.155
};

// Callee // src: PDB 1.10.155 TESNPC::SetHairColor
extern void __fastcall TESNPC_SetHairColor(TESNPC* npc, BGSColorForm* color);

// BGSChargenUtils // src: PDB 1.10.155
class BGSChargenUtils
{
    char pad0_[0x60];

public:
    TESNPC* pTargetNPC; // +0x60 // src: PDB 1.10.155

private:
    char pad1_[0x10]; // +0x68

public:
    BSTArrayHeapAllocator HairColorsAAlloc; // +0x78 // src: PDB 1.10.155
    uint32_t HairColorsA_iSize;               // +0x88 // src: PDB 1.10.155

private:
    char pad2_[0x518 - 0x8c]; // +0x8c

public:
    bool bNeedsFullUpdate; // +0x518 // src: PDB 1.10.155
};

// BGSChargenUtils_SetHairColor // src: PDB 1.10.155 BGSChargenUtils::SetHairColor
void __fastcall BGSChargenUtils_SetHairColor(BGSChargenUtils* this_, unsigned int auiIndex)
{
    if (auiIndex < this_->HairColorsA_iSize)
    {
        BGSColorForm* color = static_cast<BGSColorForm**>(this_->HairColorsAAlloc.data)[auiIndex];
        if (color != nullptr)
        {
            TESNPC_SetHairColor(this_->pTargetNPC, color);
            this_->pTargetNPC->AddChange(2048);
            this_->bNeedsFullUpdate = true;
        }
    }
}
}   // namespace ns_BGSChargenUtils_SetHairColor

// @f4 0x140cad590  game/misc/ChargenUtils.cpp:347
namespace ns_BGSChargenUtils_GetComplexionDefaultIndex {
// addr: 0x140cad590
// src: public symbol name, PC_PDB_2019 0x140cad590

// SEX
enum LocalSEX { SEX_MALE, SEX_FEMALE };

// TESNPC
class TESNPC {
public:
    // TESNPC::GetSex
    LocalSEX TESActorBase_GetSex();
};

struct ChargenRaceData {
    uint8_t pad000[0x698];
    void* defaultComplexion[2];
};

struct ChargenNPCView {
    uint8_t pad000[0x1b8];
    ChargenRaceData* race;
};

struct ChargenFormRef {
    uint8_t pad00[0x10];
    void* form;
};

struct BSTArray_BGSTextureSet_ptr {
    void** pBuffer;
    uint8_t pad08[8];
    uint32_t iSize;
};

// BGSChargenUtils
struct BGSChargenUtils {
    uint8_t pad00[0x60];
    TESNPC* pTargetNPC;
    uint8_t pad68[0x28];
    BSTArray_BGSTextureSet_ptr* pComplexionsA;
    int GetComplexionDefaultIndex();
};

// BGSChargenUtils::GetComplexionDefaultIndex
int BGSChargenUtils::GetComplexionDefaultIndex()
{
    if (pComplexionsA) {
        TESNPC* npc = pTargetNPC;
        ChargenRaceData* race = ((ChargenNPCView*)npc)->race;
        ChargenFormRef* ref = (ChargenFormRef*)race->defaultComplexion[npc->TESActorBase_GetSex()];
        void* def = ref ? ref->form : 0;
        int result = -1;
        BSTArray_BGSTextureSet_ptr* arr = pComplexionsA;
        for (uint32_t i = 0; i < arr->iSize; ++i) {
            if (result != -1)
                break;
            if (arr->pBuffer[i] == def)
                result = i;
        }
        return result;
    }
    return -1;
}
}   // namespace ns_BGSChargenUtils_GetComplexionDefaultIndex

// @f4 0x140cad680  game/misc/ChargenUtils.cpp:362
namespace ns_BGSChargenUtils_SetComplexion {

// src: symbol map (TESNPC::SetFaceDetails is bound)
class TESNPC : public TESForm {
public:
    void SetFaceDetails(void* faceDetails);
};

// A BSTArray of face detail presets.
struct FaceDetailsArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The face-editing owner of this setter; only the fields it touches are known.
struct BGSChargenUtils {
    void ApplyFaceDetails(uint32_t index);

    char unknown[0x60];
    TESNPC* pTargetNPC;                       // 60
    char unknown2[0x90 - 0x68];
    FaceDetailsArray* pComplexionsA;     // 90
    char unknown3[0x515 - 0x98];
    bool bNeedsFaceUpdate;                      // 515
};

// src: reasoned name. Gives the NPC the face details preset at index (if there is one), marks the NPC's face as
// changed (change flag 0x800) and remembers that something was edited.
void BGSChargenUtils::ApplyFaceDetails(uint32_t auiIndex)
{
    FaceDetailsArray* presets = pComplexionsA;
    if (auiIndex < presets->base.size) {
        void* preset = ((void**)presets->heap.data)[auiIndex];
        if (preset) {
            pTargetNPC->SetFaceDetails(preset);
            pTargetNPC->AddChange(0x800);
            bNeedsFaceUpdate = true;
        }
    }
}
}   // namespace ns_BGSChargenUtils_SetComplexion

// @f4 0x140cad6d0  game/misc/ChargenUtils.cpp:376
namespace ns_BGSChargenUtils_GetHeadPartDefaultIndex {

class BGSHeadPart
{
public:
    enum HeadPartType
    {
        HeadPartMisc = 0,
    };
};

class TESRace
{
public:
    BGSHeadPart* GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t unk00[0x1b8];
    TESRace* pFormRace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& aItem) const
    {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i)
        {
            if (idx != 0xffffffff)
                break;
            if (static_cast<T*>(data)[i] == aItem)
                idx = i;
        }
        return idx;
    }
};

class BGSChargenUtils
{
public:
    unsigned int GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const;

    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint8_t unk68[0x30];
    BSTArray<BGSHeadPart*> HeadPartsA[10];
};

// src: PC_PDB_2019 0x140cad6d0
unsigned int BGSChargenUtils::GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const
{
    TESNPC* npc = pTargetNPC;
    TESRace* race = npc->pFormRace;
    BGSHeadPart* defaultPart = race->GetDefaultHeadPart(npc->GetSex(), aeType);
    return HeadPartsA[aeType].Find(defaultPart);
}
}   // namespace ns_BGSChargenUtils_GetHeadPartDefaultIndex

// @f4 0x140cad760  game/misc/ChargenUtils.cpp:385
namespace ns_BGSChargenUtils_GetHeadPartIndex {
struct ContainerEntry {
    uint8_t unk00[0x98];
    void* items;
    uint8_t unk98[0x8];
    uint32_t count;
};

class TESNPC;
struct BGSChargenUtils {
    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint32_t GetHeadPartIndex(int index) const;
};

void* TESNPC_GetHeadPart_2(void* owner, int index);

uint32_t BGSChargenUtils::GetHeadPartIndex(int aeType) const
{
    void* target = TESNPC_GetHeadPart_2(pTargetNPC, aeType);
    ContainerEntry* entry = (ContainerEntry*)((char*)this + (int64_t)aeType * 24);
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < entry->count && found == UINT32_MAX; ++i) {
        if (((void**)entry->items)[i] == target)
            found = i;
    }
    return found;
}
}   // namespace ns_BGSChargenUtils_GetHeadPartIndex

// @f4 0x140cad7d0  game/misc/ChargenUtils.cpp:391
namespace ns_BGSChargenUtils_SetHeadPart {
struct LocalItem;
struct Race;


// src: symbol map - TESNPC (slot 13 is TESForm::AddChange).
class TESNPC {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t changeFlags);

    SEX GetSex();

    uint8_t pad008[0x1b0];
    Race* pFormRace;   // 1b8
};

// Item currently in a slot, remove it, add one.
LocalItem* TESNPC_GetHeadPart_2(TESNPC* npc, int slot);
void TESNPC_RemoveHeadPart(TESNPC* npc, LocalItem* item, bool update);
void TESNPC_AddHeadPart(TESNPC* npc, LocalItem* item, bool update, void* reserved, bool notify);
// The race's default item for a sex and slot.
LocalItem* TESRace_GetDefaultHeadPart(Race* race, SEX sex, int slot);

struct Handle {
    uint32_t iBits;
};
// Resolve the owner reference.
void* Actor_GetActorHandle(void* owner, Handle* handle);
// Notify the manager that a slot's item changed.
void TaskQueueInterface_QueueReplaceHeadPart(void* manager, void* reference, LocalItem* oldItem, LocalItem* newItem);
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct ItemList {
    LocalItem** data;   // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10
};

struct BGSChargenUtils {
    uint8_t pad000[0x58];
    void* rTargetActor;                     // 058
    TESNPC* pTargetNPC;                     // 060
    uint8_t pad068[0x30];
    ItemList choices[3];    // 098
    uint8_t pad0e0[0x438];
    bool bNeedsFullUpdate;                      // 518

    void BGSChargenUtils_SetHeadPart(int slot, uint32_t index);
};

// Put choice `index` of the slot's list on the NPC (or the race default), and record the change.
void BGSChargenUtils::BGSChargenUtils_SetHeadPart(int slot, uint32_t auiIndex)
{
    LocalItem* poldPart = TESNPC_GetHeadPart_2(pTargetNPC, slot);
    if (poldPart != NULL)
    {
        TESNPC_RemoveHeadPart(pTargetNPC, poldPart, true);
    }
    LocalItem* pnewPart = NULL;
    if (auiIndex < choices[slot].size)
    {
        pnewPart = choices[slot].data[auiIndex];
    }
    if (pnewPart == NULL)
    {
        Race* race = pTargetNPC->pFormRace;
        pnewPart = TESRace_GetDefaultHeadPart(race, pTargetNPC->GetSex(), slot);
    }
    if (pnewPart != NULL)
    {
        TESNPC_AddHeadPart(pTargetNPC, pnewPart, true, NULL, true);
    }
    if (poldPart != pnewPart)
    {
        pTargetNPC->AddChange(0x800);
        if (slot == 2)
        {
            void* manager = TaskQueueInterface_pInstance;
            Handle handle;
            TaskQueueInterface_QueueReplaceHeadPart(manager, Actor_GetActorHandle(rTargetActor, &handle), poldPart, pnewPart);
        }
        else
        {
            bNeedsFullUpdate = true;
        }
    }
}
}   // namespace ns_BGSChargenUtils_SetHeadPart

// @f4 0x140cad8d0  game/misc/ChargenUtils.cpp:423
namespace ns_BGSChargenUtils_GetHeadPartTypeFromFacialRegion {
struct FacialBoneRegion { char pad00[0x3c]; int eAssociatedHeadPartType; };   // the members used here

FacialBoneRegion* TESRace_GetFacialBoneRegion_uint(char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
uint32_t BGSChargenUtils_GetHeadPartTypeFromFacialRegion(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    FacialBoneRegion* pregion = TESRace_GetFacialBoneRegion_uint(value2);
    if (pregion != 0) {
        uint32_t value4 = pregion->eAssociatedHeadPartType;
        return value4;
    }
    return BGSHeadPart::HeadPartCount;
}
}   // namespace ns_BGSChargenUtils_GetHeadPartTypeFromFacialRegion

// @f4 0x140cad910  game/misc/ChargenUtils.cpp:432
namespace ns_BGSChargenUtils_GetFacialRegionFromHeadPartType {
// addr: 0x140cad910
// src: public symbol PC_PDB_2019 0x140cad910
// BGSChargenUtils::GetFacialRegionFromHeadPartType

void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct RegionPair { int32_t key; int32_t value; };
struct BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int : RegionPair { BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* pNext; };
struct BSTDefaultScatterTable_BGSHeadPart_HeadPartType_unsigned_int
{
    char pad[4];
    uint32_t uiSize;
    char pad08[8];
    BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* pTerminator;
    char pad18[8];
    BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* pTable;
    __forceinline BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* FindEntry(int32_t key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        if (!pTable) return 0;
        BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* entry = &pTable[hash & (uiSize - 1)];
        if (!entry || !entry->pNext) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->pNext;
        } while (entry && entry != pTerminator);
        return 0;
    }
    __forceinline RegionPair* Find(int32_t key) const
    {
        BSTScatterTableEntry_BGSHeadPart_HeadPartType_unsigned_int* e = FindEntry(key);
        return e ? e : 0;
    }
};

class BGSChargenUtils
{
public:
    char pad0[0x280];
    BSTDefaultScatterTable_BGSHeadPart_HeadPartType_unsigned_int map;

    int32_t BGSChargenUtils_GetFacialRegionFromHeadPartType(int32_t aeType) const;
};

int32_t BGSChargenUtils::BGSChargenUtils_GetFacialRegionFromHeadPartType(int32_t aeType) const
{
    int32_t result = -1;
    RegionPair* found = map.Find(aeType);
    if (found)
        result = found->value;
    return result;
}
}   // namespace ns_BGSChargenUtils_GetFacialRegionFromHeadPartType

// @f4 0x140cad9a0  game/misc/ChargenUtils.cpp:442
namespace ns_BGSChargenUtils_GetBanterEventFromFacialRegion {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiStart);
}

struct LooksMenuEvent {
    enum EventType {
        EVENT_NONE = 0
    };
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// A hash map keyed by a CRC of the key.
template <class Key, class Value>
class BSTHashMap {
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

    bool GetValue(const Key& aKey, Value& arValue) const
    {
        const Entry* entry = GetAt(pTable, Hash(aKey), aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    static unsigned int Hash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};

class BGSChargenUtils {
public:
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned int auiRegionID) const;

    char pad000[0x2a8];
    BSTHashMap<unsigned int, LooksMenuEvent::EventType> RegionIDToEventTypeMap;
};

// src: PC_PDB_2019 0x140cad9a0
LooksMenuEvent::EventType BGSChargenUtils::GetBanterEventFromFacialRegion(unsigned int auiRegionID) const
{
    LooksMenuEvent::EventType eType = LooksMenuEvent::EVENT_NONE;
    RegionIDToEventTypeMap.GetValue(auiRegionID, eType);
    return eType;
}
}   // namespace ns_BGSChargenUtils_GetBanterEventFromFacialRegion

// @f4 0x140cada30  game/misc/ChargenUtils.cpp:452
namespace ns_BGSChargenUtils_GetFacialRegionFromTextureValue {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    unsigned int Key;
    unsigned int Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;

    __forceinline BSTScatterTableEntry_unsigned_int_unsigned_int* find(unsigned int key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        BSTScatterTableEntry_unsigned_int_unsigned_int* table = pTable;
        if (!table) {
            return 0;
        }
        BSTScatterTableEntry_unsigned_int_unsigned_int* found = 0;
        BSTScatterTableEntry_unsigned_int_unsigned_int* entry = &table[crc & (uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
        return found;
    }
};

class BGSChargenUtils {
public:
    unsigned int GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const;

private:
    uint64_t unk00[55];
    BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable TextureValueToFacialBoneRegionMap;
};

// src: PC_PDB_2019 0x140cada30
unsigned int BGSChargenUtils::GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const
{
    unsigned int result = 0xFFFFFFFFu;
    BSTScatterTableEntry_unsigned_int_unsigned_int* entry = TextureValueToFacialBoneRegionMap.find(auiTextureVal);
    if (entry) {
        result = entry->Value;
    }
    return result;
}
}   // namespace ns_BGSChargenUtils_GetFacialRegionFromTextureValue

// @f4 0x140cadc00  game/misc/ChargenUtils.cpp:460
namespace ns_BGSChargenUtils_RandomizeHead {
struct BGSChargenUtils;
struct TESNPC;
struct BSTArray_BGSTextureSet_ptr;
struct Object4;

struct BGSChargenUtils
{
    uint8_t pad0[0x60];
    TESNPC* pTargetNPC; // +0x60
    uint8_t pad68[0x10];
    void* HairColorsA_pBuffer; // +0x78
    uint8_t pad80[0x8];
    unsigned int HairColorsA_iSize; // +0x88
    uint8_t pad8c[0x4];
    BSTArray_BGSTextureSet_ptr* pComplexionsA; // +0x90
    uint8_t pad98[0x10];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x46c];
    unsigned char bNeedsFaceUpdate; // +0x515
    uint8_t pad516[0x2];
    unsigned char bNeedsFullUpdate; // +0x518
    void RandomizeHead();
};

struct TESNPC
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void* AddChange(int);
};

struct BSTArray_BGSTextureSet_ptr
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x8];
    unsigned int iSize; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

unsigned char BGSHeadPart_GetMustHeadPartBeUnique(int);
void* TESNPC_SetHairColor(void*, void*);
void* TESNPC_SetFaceDetails(void*, void*);
void* BGSChargenUtils_SetHeadPart(BGSChargenUtils*, int, int);
int BSRandom_UnsignedInt_uint_2(int, int);

void BGSChargenUtils::RandomizeHead()
{
    int value2;
    if (HairColorsA_iSize != 0)
    {
        int result = BSRandom_UnsignedInt_uint_2(0, HairColorsA_iSize);
        value2 = result;
    }
    else
    {
        value2 = -1;
    }
    if ((unsigned int)value2 < HairColorsA_iSize && (((void**)HairColorsA_pBuffer)[(unsigned int)value2]) != 0)
    {
        TESNPC_SetHairColor(pTargetNPC, ((void**)HairColorsA_pBuffer)[(unsigned int)value2]);
        pTargetNPC->AddChange(0x800);
        bNeedsFullUpdate = 1;
    }
    int value6;
    if (pComplexionsA->iSize != 0)
    {
        int result4 = BSRandom_UnsignedInt_uint_2(0, pComplexionsA->iSize);
        value6 = result4;
    }
    else
    {
        value6 = -1;
    }
    if ((unsigned int)value6 < pComplexionsA->iSize && (((void**)pComplexionsA->pBuffer)[(unsigned int)value6]) != 0)
    {
        TESNPC_SetFaceDetails(pTargetNPC, ((void**)pComplexionsA->pBuffer)[(unsigned int)value6]);
        pTargetNPC->AddChange(0x800);
        bNeedsFaceUpdate = 1;
    }
    unsigned int i = 0;
    Object4* cur2 = (Object4*)&ma8;
    do
    {
        unsigned char result7 = BGSHeadPart_GetMustHeadPartBeUnique(i);
        if (result7 != 0)
        {
            int value13;
            if (cur2->m0 != 0)
            {
                int result8 = BSRandom_UnsignedInt_uint_2(0, cur2->m0);
                value13 = result8;
            }
            else
            {
                value13 = -1;
            }
            BGSChargenUtils_SetHeadPart(this, i, value13);
        }
        i = i + 1;
        cur2 = (Object4*)((uint8_t*)cur2 + 0x18);
    } while (((unsigned int)(i)) < 0xa);
    pTargetNPC->AddChange(0x800);
}
}   // namespace ns_BGSChargenUtils_RandomizeHead

// @f4 0x140cadd20  game/misc/ChargenUtils.cpp:527
namespace ns_BGSChargenUtils_GetFacialBoneRegionCount {
uint64_t TESActorBase_GetSex(uint64_t);

uint32_t BGSChargenUtils_GetFacialBoneRegionCount(const BGSChargenUtils* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pTargetNPC);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
    const uint64_t callResult1 = TESActorBase_GetSex(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)))) * 8) + 0x698);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x40);
        if (!(value5 == 0)) {
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x10);
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BGSChargenUtils_GetFacialBoneRegionCount

// @f4 0x140cadd70  game/misc/ChargenUtils.cpp:535
namespace ns_BGSChargenUtils_GetFacialBoneRegionID {
struct FacialBoneRegion { char pad00[0x88]; unsigned int uiID; };   // the members used here

extern "C" uint32_t TESActorBase_GetSex(void* self);
extern "C" FacialBoneRegion* TESRace_GetFacialBoneRegionByIndex(void* self, uint32_t a, uint32_t b);

extern "C" int BGSChargenUtils_GetFacialBoneRegionID(const BGSChargenUtils* self, uint32_t auiIndex)
{
    void* p = self->pTargetNPC;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1b8);
    uint32_t v = TESActorBase_GetSex(p);
    FacialBoneRegion* pregion = TESRace_GetFacialBoneRegionByIndex(q, v, auiIndex);
    if (pregion != nullptr) {
        return pregion->uiID;
    }
    return -1;
}
}   // namespace ns_BGSChargenUtils_GetFacialBoneRegionID

// @f4 0x140caddd0  game/misc/ChargenUtils.cpp:545
namespace ns_BGSChargenUtils_GetFacialBoneRegionName {
char* TESRace_GetFacialBoneRegion_uint(char*);
void BGSLocalizedString_QString(char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void BGSChargenUtils_GetFacialBoneRegionName(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    char* result3 = TESRace_GetFacialBoneRegion_uint(value2);
    if (result3 != 0) {
        BGSLocalizedString_QString((result3 + 0x28));
    }
}
}   // namespace ns_BGSChargenUtils_GetFacialBoneRegionName

// @f4 0x140cade10  game/misc/ChargenUtils.cpp:565
namespace ns_BGSChargenUtils_GetFacialBoneRegionValue {
struct BGSChargenUtils_AxisRemappingData
{
    int32_t AxisMap[6];
};

struct ChannelEntry
{
    uint32_t key;
    BGSChargenUtils_AxisRemappingData mapping;
    ChannelEntry* next;
};

struct ChannelTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ChannelEntry* chainEnd;
    void* allocator;
    ChannelEntry* entries;

    __forceinline void Find(const ChannelEntry*& found, ChannelEntry* buckets, uint32_t hash, uint32_t key) const
    {
        found = 0;
        if (buckets)
        {
            const ChannelEntry* slot = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (slot && slot->next)
            {
                do
                {
                    if (slot->key == key)
                    {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != chainEnd);
            }
        }
    }

    __forceinline bool Lookup(uint32_t key, uint32_t hash, BGSChargenUtils_AxisRemappingData& mapping) const
    {
        const ChannelEntry* entry;
        Find(entry, entries, hash, key);
        bool found = entry != 0;
        if (found)
        {
            mapping.AxisMap[0] = entry->mapping.AxisMap[0];
            mapping.AxisMap[1] = entry->mapping.AxisMap[1];
            mapping.AxisMap[2] = entry->mapping.AxisMap[2];
            mapping.AxisMap[3] = entry->mapping.AxisMap[3];
            mapping.AxisMap[4] = entry->mapping.AxisMap[4];
            mapping.AxisMap[5] = entry->mapping.AxisMap[5];
        }
        return found;
    }

};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct BGSCharacterMorph_Transform
{
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct ChannelCatalog;
struct AnimationGraph
{
    ChannelCatalog* Catalog() const
    {
        return *reinterpret_cast<ChannelCatalog* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }
};

struct BGSChargenUtils
{
    float BGSChargenUtils_GetFacialBoneRegionValue(uint32_t key, int32_t channel);

    AnimationGraph* Graph() const
    {
        return *reinterpret_cast<AnimationGraph* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

    const ChannelTable& Overrides() const
    {
        return *reinterpret_cast<const ChannelTable*>(reinterpret_cast<const char*>(this) + 0x190);
    }
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void* TESRace_GetFacialBoneRegion_uint(ChannelCatalog* catalog, uint32_t key);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void TESNPC_GetFacialBoneRegionTransform(AnimationGraph* graph, uint32_t key, BGSCharacterMorph_Transform* values);

float BGSChargenUtils::BGSChargenUtils_GetFacialBoneRegionValue(uint32_t auiID, int32_t aeAxis)
{
    float fvalue = 0.0f;
    if (TESRace_GetFacialBoneRegion_uint(this->Graph()->Catalog(), auiID))
    {
        bool binvertValue = false;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, auiID, 0);
        BGSChargenUtils_AxisRemappingData kaxisMap;
        if (this->Overrides().Lookup(auiID, hash, kaxisMap))
        {
            if (aeAxis <= BGSCharacterMorph::Axis_RotZ)
            {
                const int32_t iremap = kaxisMap.AxisMap[aeAxis];
                aeAxis = abs(iremap) - 1;
                if (iremap < 0)
                    binvertValue = true;
            }
        }

        BGSCharacterMorph_Transform ktransform =
        {
            { NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z },
            { NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z },
            { NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z }
        };
        TESNPC_GetFacialBoneRegionTransform(this->Graph(), auiID, &ktransform);
        switch (aeAxis)
        {
        case BGSCharacterMorph::Axis_PosX: fvalue = ktransform.kPosition.x; break;
        case BGSCharacterMorph::Axis_PosY: fvalue = ktransform.kPosition.y; break;
        case BGSCharacterMorph::Axis_PosZ: fvalue = ktransform.kPosition.z; break;
        case BGSCharacterMorph::Axis_RotX: fvalue = ktransform.kRotation.x; break;
        case BGSCharacterMorph::Axis_RotY: fvalue = ktransform.kRotation.y; break;
        case BGSCharacterMorph::Axis_RotZ: fvalue = ktransform.kRotation.z; break;
        case BGSCharacterMorph::Axis_ScaleX: fvalue = ktransform.kScale.x; break;
        case BGSCharacterMorph::Axis_ScaleY: fvalue = ktransform.kScale.y; break;
        case BGSCharacterMorph::Axis_ScaleZ: fvalue = ktransform.kScale.z; break;
        }
        if (binvertValue)
            fvalue *= -1.0f;
    }
    return fvalue;
}
}   // namespace ns_BGSChargenUtils_GetFacialBoneRegionValue

// @f4 0x140cae010  game/misc/ChargenUtils.cpp:632
namespace ns_BGSChargenUtils_SetFacialBoneRegionValue {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
namespace BGSCharacterMorph {
enum Axis {
  Axis_PosX, Axis_PosY, Axis_PosZ, Axis_RotX, Axis_RotY, RotZ, Axis_ScaleX, Axis_ScaleY, Axis_ScaleZ
};
struct Transform {
  NiPoint3 kPosition, kRotation, kScale;
  Transform() {
    kPosition = NiPoint3_ZERO;
    kRotation = NiPoint3_ZERO;
    kScale = NiPoint3_ZERO;
  }
};
class FacialBoneRegion {
public:
  char data[0x88];
  unsigned uiID;
};
} // namespace BGSCharacterMorph
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class TESRace {
public:
  BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned) const;
};
class TESNPC {
public:
  char form[0x1b8];
  TESRace *pFormRace;
  TESRace *GetRace() const { return pFormRace; }
  void GetFacialBoneRegionTransform(unsigned,
                                    BGSCharacterMorph::Transform &) const;
  void SetFacialBoneRegionTransform(unsigned,
                                    const BGSCharacterMorph::Transform &);
  void AddChange(unsigned flags) {
    ((::TESNPC *)this)->AddChange(flags);
  }
};
class BGSChargenUtils {
public:
  struct AxisRemappingData {
    int AxisMap[6];
  };
  struct RemapEntry {
    unsigned key;
    AxisRemappingData value;
    RemapEntry *next;
  };
  struct RemapMap {
    void *base;
    unsigned flags, capacity, freeCount, freeIndex;
    RemapEntry *sentinel;
    void *allocator;
    RemapEntry *entries;
    __forceinline bool Get(unsigned key, AxisRemappingData &out) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
      RemapEntry *found = 0;
      if (entries) {
        RemapEntry *e = entries + (hash & (capacity - 1));
        if (e && e->next) {
          do {
            if (e->key == key) {
              found = e;
              break;
            }
            e = e->next;
          } while (e && e != sentinel);
        }
      }
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char pad0[0x188 - 0x68];
  RemapMap FacialBoneRegionAxisRemapping;
  char pad1[0x515 - 0x1b8];
  bool bNeedsFaceUpdate;
  void SetFacialBoneRegionValue(unsigned, BGSCharacterMorph::Axis, float);
};
using namespace BGSCharacterMorph;
// src: PC_PDB_2019 0x140cae010
void BGSChargenUtils::SetFacialBoneRegionValue(unsigned auiID, Axis aeAxis,
                                               float afValue) {
  FacialBoneRegion *pregion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiID);
  if (pregion) {
    AxisRemappingData kaxisMap;
    if (FacialBoneRegionAxisRemapping.Get(auiID, kaxisMap) && aeAxis <= ::BGSCharacterMorph::Axis_RotZ) {
      int iremap = kaxisMap.AxisMap[aeAxis];
      aeAxis = static_cast<Axis>((iremap < 0 ? -iremap : iremap) - 1);
      if (iremap < 0)
        afValue *= -1.0f;
    }
    Transform ktransform;
    pTargetNPC->GetFacialBoneRegionTransform(auiID, ktransform);
    switch (aeAxis) {
    case Axis_PosX:
      ktransform.kPosition.x = afValue;
      break;
    case Axis_PosY:
      ktransform.kPosition.y = afValue;
      break;
    case Axis_PosZ:
      ktransform.kPosition.z = afValue;
      break;
    case Axis_RotX:
      ktransform.kRotation.x = afValue;
      break;
    case Axis_RotY:
      ktransform.kRotation.y = afValue;
      break;
    case RotZ:
      ktransform.kRotation.z = afValue;
      break;
    case Axis_ScaleX:
    case Axis_ScaleY:
    case Axis_ScaleZ:
      ktransform.kScale.x = afValue;
      break;
    }
    pTargetNPC->SetFacialBoneRegionTransform(pregion->uiID, ktransform);
    pTargetNPC->AddChange(0x800);
    bNeedsFaceUpdate = true;
  }
}
}   // namespace ns_BGSChargenUtils_SetFacialBoneRegionValue

// @f4 0x140cae210  game/misc/ChargenUtils.cpp:695
namespace ns_BGSChargenUtils_GetValidBoneRegionScalingAxis {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    enum Axis
    {
        AXIS_X = 0,
    };

    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cRegionData[0x70];
        BSTArray<unsigned int> AssociatedMorphSlidersA;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pFormRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// The axis remapping of a bone region: for each axis a signed 1-based axis (names assumed).
struct BGSChargenUtils_AxisRemappingData
{
    int AxisMap[6];
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, AxisRemap>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class AxisRemapMap
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x00
        BGSChargenUtils_AxisRemappingData kValue;     // 0x04
        Entry* pNext;         // 0x20
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the axis remaps at 0x190, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);

    char cData00[0x60];
    TESNPC* pTargetNPC;              // 0x60
    char cData68[0x190 - 0x68];
    AxisRemapMap kAxisRemaps;  // 0x190
    char cData1b8[0x1f0 - 0x1b8];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether the (remapped) axis is one the facial bone region can scale along.
// src: PC_PDB_2019 0x140cae210
bool BGSChargenUtils::GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool bValid = false;
    const TESRace* pRace = pTargetNPC->pFormRace;
    const BGSCharacterMorph::FacialBoneRegion* pregion = pRace->GetFacialBoneRegion(auiID);
    if (pregion)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiID, 0);
        const AxisRemapMap::Entry* pEntry = kAxisRemaps.Find(auiID, uiHash);
        const bool bFound = pEntry != 0;
        int iAxis = aeAxis;
        BGSChargenUtils_AxisRemappingData kaxisMap;
        if (bFound)
            kaxisMap = pEntry->kValue;
        if (bFound && iAxis <= 5)
            iAxis = abs(kaxisMap.AxisMap[iAxis]) - 1;
        bValid = (pregion->GetEffectiveAxes() & (1 << iAxis)) > 0;
    }
    return bValid;
}
}   // namespace ns_BGSChargenUtils_GetValidBoneRegionScalingAxis

// @f4 0x140cae320  game/misc/ChargenUtils.cpp:724
namespace ns_BGSChargenUtils_GetBoneRegionSliderExists {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    class FacialBoneRegion
    {
    public:
        char cRegionData[0x70];
        BSTArray<unsigned int> AssociatedMorphSlidersA;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pFormRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetBoneRegionSliderExists(unsigned int auiRegionID) const;

    char cData00[0x60];
    TESNPC* pTargetNPC;              // 0x60
    char cData68[0x1f0 - 0x68];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether any slider of a facial bone region is in use.
// src: PC_PDB_2019 0x140cae320
bool BGSChargenUtils::GetBoneRegionSliderExists(unsigned int auiRegionID) const
{
    bool bExists = false;
    const TESRace* pRace = pTargetNPC->pFormRace;
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pRace->GetFacialBoneRegion(auiRegionID);
    if (pRegion)
    {
        for (BSTArray<unsigned int>::const_iterator it = pRegion->AssociatedMorphSlidersA.begin(), itEnd = pRegion->AssociatedMorphSlidersA.end(); it != itEnd; ++it)
        {
            if (kSliderIDs.Contains(*it))
            {
                bExists = true;
                break;
            }
        }
    }
    return bExists;
}
}   // namespace ns_BGSChargenUtils_GetBoneRegionSliderExists

// @f4 0x140cae410  game/misc/ChargenUtils.cpp:751
namespace ns_BGSChargenUtils_GetValidBoneRegionSliderAxis {
// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


// src: PC_PDB_2019 array allocator and base
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }
};

// src: PC_PDB_2019 scatter table types and reasoned member names
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    unsigned __int64 : 64;
    unsigned int : 32;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    unsigned __int64 : 64;
    Entry* entries;

    const Entry* GetAt(const Entry* table, unsigned int crc, const Key& key) const
    {
        if (!table) {
            return nullptr;
        }
        const Entry* entry = table + (crc & (capacity - 1));
        const Entry* match = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        const Entry* entry = GetAt(entries, crc, key);
        if (entry) {
            value = entry->value;
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 event source type and reasoned member names


// src: PC_PDB_2019 morph types and reasoned slider ID member name
namespace BGSCharacterMorph {
enum Axis : int;

class FacialBoneRegion {
    // Partial layout through the slider IDs.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;

public:
    BSTArray<unsigned int> AssociatedMorphSlidersA;
};
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int id) const;
};

// src: RTTI for TESActorBase and TESNPC, reasoned for the race member
class TESActorBase {
    // Partial layout through the inherited actor form data.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

class TESNPC : public TESActorBase {
    unsigned __int64 : 64;

public:
    TESRace* pFormRace;
};

// src: PC_PDB_2019 0x140cae410
class BGSTextureSet;
struct ChargenCharacterUpdateEvent;

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
    struct AxisRemappingData;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int> SliderAxisMapping;

public:
    bool GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
};

// src: PC_PDB_2019 0x140cae410
bool BGSChargenUtils::GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool validAxis = false;
    const TESRace* race = pTargetNPC->pFormRace;
    const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(auiID);
    if (region) {
        auto slider = region->AssociatedMorphSlidersA.begin();
        const auto end = region->AssociatedMorphSlidersA.end();
        for (; slider != end; ++slider) {
            const unsigned int sliderID = *slider;
            int mappedAxis = 0;
            SliderAxisMapping.GetAt(sliderID, mappedAxis);
            if (abs(mappedAxis) - 1 == aeAxis) {
                validAxis = true;
            }
        }
    }
    return validAxis;
}
}   // namespace ns_BGSChargenUtils_GetValidBoneRegionSliderAxis

// @f4 0x140cae550  game/misc/ChargenUtils.cpp:773
namespace ns_BGSChargenUtils_GetFacialBoneRegionSliderValue {
// BGSChargenUtils::GetFacialBoneRegionSliderValue: the target NPC's morph slider value for one axis of a facial bone
// region: the region's first slider mapped to that axis (negated when it is mapped to the opposite direction).

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(data); }
};

namespace BGSCharacterMorph
{
    enum Axis
    {
    };

    // src: reasoned layout (only the region's slider IDs are used here)
    class FacialBoneRegion
    {
    public:
        char pad00[0x70];
        BSTArray<unsigned int, BSTArrayHeapAllocator> AssociatedMorphSlidersA;   // 0x70
    };
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: reasoned layout (only the race at 0x1b8 is used here)
class TESNPC
{
public:
    float GetMorphSliderValue(unsigned int auiID) const;
    // src: reasoned name (the race from the NPC's race form component)
    TESRace* GetRace() const { return pFormRace; }

    char pad000[0x1b8];
    TESRace* pFormRace;   // 0x1b8
};

// BSTHashMap<unsigned int, int, BSTDefaultScatterTable>, as far as the lookup needs it.
class BSTHashMap_unsigned_int_int_BSTDefaultScatterTable
{
public:
    struct Entry
    {
        unsigned int Key;   // 00
        int Value;           // 04
        Entry* pNext;         // 08
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetValue(unsigned int auiKey, int& ariValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        const Entry* pEntry = Find(auiKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            ariValue = pEntry->Value;
        return bFound;
    }

    char pad00[0xc];
    unsigned int uiSize;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;       // 0x14
    Entry* pTerminator;          // 0x18
    char pad20[0x8];
    Entry* pTable;           // 0x28
};

class BGSChargenUtils
{
public:
    float GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis);

    char pad000[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad068[0x1e8 - 0x68];
    BSTHashMap_unsigned_int_int_BSTDefaultScatterTable SliderAxisMapping;    // 0x1e8
};

// src: PC_PDB_2019 0x140cae550
float BGSChargenUtils::GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis)
{
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiRegionID);
    unsigned int uiCount;
    if (pRegion && (uiCount = pRegion->AssociatedMorphSlidersA.QSize()) != 0)
    {
        bool bNegative = false;
        int iaxisMap = 0;
        unsigned int uiSlider = 0xffffffff;
        const unsigned int* pIDs = pRegion->AssociatedMorphSlidersA.QBuffer();
        const unsigned int* pEnd = pIDs + uiCount;
        // Q14: the walk uses the array's iterator against a plain end pointer (the iterator object takes the game's rbx)
        for (BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator it(pIDs); it.p != pEnd; ++it)
        {
            unsigned int uiID = *it;
            if (SliderAxisMapping.GetValue(uiID, iaxisMap))
            {
                if (iaxisMap == aeAxis + 1)
                {
                    uiSlider = uiID;
                    break;
                }
                if (iaxisMap == -1 - aeAxis)
                {
                    bNegative = true;
                    uiSlider = uiID;
                    break;
                }
            }
        }
        if (iaxisMap)
        {
            float fvalue = pTargetNPC->GetMorphSliderValue(uiSlider);
            if (bNegative)
                fvalue *= -1.0f;
            return fvalue;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace ns_BGSChargenUtils_GetFacialBoneRegionSliderValue

// @f4 0x140caea60  game/misc/ChargenUtils.cpp:907
namespace ns_BGSChargenUtils_GetFacialMorphPresetCount {
// BGSChargenUtils::GetFacialMorphPresetCount (0x140caea60): how many morph presets the region's morph group has.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BGSCharacterMorph
{
    struct Group;
    struct Preset;
}

template <class T>
class PresetArray
{
public:
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad0c;
    unsigned int uiSize;        // 10
};

class BGSChargenUtils
{
public:
    unsigned int GetFacialMorphPresetCount(unsigned int auiRegionID) const;
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(unsigned int auiRegionID) const;

    char cPad000[0x2f0];
    BSTHashMap<const BGSCharacterMorph::Group*, PresetArray<BGSCharacterMorph::Preset>*> MorphPresets;   // 2f0
};

// src: PC_PDB_2019 0x140caea60
unsigned int BGSChargenUtils::GetFacialMorphPresetCount(unsigned int auiRegionID) const
{
    unsigned int uiCount = 0;
    do
    {
        const BGSCharacterMorph::Group* pGroup = GetMorphGroupFromBoneRegion(auiRegionID);
        if (!pGroup)
            break;
        PresetArray<BGSCharacterMorph::Preset>* ppresetsA;
        if (MorphPresets.GetValue(pGroup, ppresetsA))
            uiCount = ppresetsA->uiSize;
    } while (false);
    return uiCount;
}
}   // namespace ns_BGSChargenUtils_GetFacialMorphPresetCount

// @f4 0x140caeb10  game/misc/ChargenUtils.cpp:923
namespace ns_BGSChargenUtils_GetFacialMorphPresetName {
namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& arString);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aCRC, uint64_t aData, uint32_t aSeed);
}

struct Owner;
void* ScatterTableFindValue(Owner* apOwner, unsigned int auiRegionID);

struct Preset
{
    char name[0x20];                    // 0x00
};

struct BSTArray_BGSCharacterMorph_Preset
{
    Preset* pBuffer;            // 0x00
    char pad08[0x8];
    uint32_t iSize;                    // 0x10
};

struct BSTScatterTableEntry
{
    void* Key;                          // 0x00
    BSTArray_BGSCharacterMorph_Preset* Value;       // 0x08
    BSTScatterTableEntry* pNext;           // 0x10
};

struct BSTHashMap
{
    char pad00[0xc];
    uint32_t uiSize;                // 0x0c
    char pad10[0x8];
    BSTScatterTableEntry* pTerminator;      // 0x18
    char pad20[0x8];
    BSTScatterTableEntry* pTable;       // 0x28

    BSTScatterTableEntry* FindEntry(void* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
        BSTScatterTableEntry* out = 0;
        if (pTable)
        {
            BSTScatterTableEntry* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == key)
                    {
                        out = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return out;
    }

    bool GetAt(void* const& key, BSTArray_BGSCharacterMorph_Preset*& out) const
    {
        BSTScatterTableEntry* entry = FindEntry(key);
        bool found = entry != 0;
        if (found)
            out = entry->Value;
        return found;
    }
};

class BGSChargenUtils
{
public:
    const char* BGSChargenUtils_GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const;

    char pad00[0x2f0];
    BSTHashMap MorphPresets;      // 0x2f0
};

// addr: 0x140caeb10
// src: reasoned from PC_PDB_2019 0x140caeb10 (BGSChargenUtils::GetFacialMorphPresetName)
const char* BGSChargenUtils::BGSChargenUtils_GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const
{
    const char* result = 0;
    void* pGroup = ScatterTableFindValue((Owner*)this, auiRegionID);
    if (pGroup)
    {
        BSTArray_BGSCharacterMorph_Preset* presets;
        if (MorphPresets.GetAt(pGroup, presets))
        {
            if (auiPresetIndex <= presets->iSize)
                result = GetTextAfterLocalizationId(*reinterpret_cast<const detail::BSFixedString<char, true>*>(presets->pBuffer[auiPresetIndex].name));
        }
    }
    return result;
}
}   // namespace ns_BGSChargenUtils_GetFacialMorphPresetName

// @f4 0x140caf1d0  game/misc/ChargenUtils.cpp:1049
namespace ns_BGSChargenUtils_GetFacialRegionSupportsIntensity {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BGSCharacterMorph {
struct Group;
}
namespace BGSCharacterTint {
namespace Template {
struct Group;
struct Entry {
  char pad[0x1e];
  unsigned char flags;
};
}
}

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

template <class K, class V> struct ScatterKernel {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const K &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline Entry *Find(const K &key) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const K &key, V &out) const {
    Entry *found = Find(key);
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
template <class K, class V> struct ScatterMap {
  void *tableState;
  ScatterKernel<K, V> kernel;
};

class BGSChargenUtils {
public:
  typedef BGSCharacterTint::Template::Group TintGroup;
  typedef BGSCharacterTint::Template::Entry TintEntry;
  char eventSourceAndArrays[0x218];
  ScatterMap<unsigned int, const BGSCharacterMorph::Group *> RegionIDToMorphGroupMap;
  ScatterMap<unsigned int, const TintGroup *> RegionIDToTintGroupMap;
  char otherMaps[0x320 - 0x278];
  BSTArray<const TintGroup *> FacePartCustomizationGroupsA;
  BSTArray<BSTArray<const TintEntry *> *> FacePartCustomizationGroupEntriesA;
  bool GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 0x140caf1d0
bool BGSChargenUtils::GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const {
  bool bSupports = false;
  const BGSCharacterMorph::Group *pmorphGroup;
#ifdef __clang__
  // The game never sets this when the region is not in the map. Visual C++ keeps the hash of the region in the same place,
  // so the game finds something other than 0 there and answers true.
  pmorphGroup = reinterpret_cast<const BGSCharacterMorph::Group *>(1);
#endif
  RegionIDToMorphGroupMap.kernel.GetAt(auiRegionID, pmorphGroup);
  if (pmorphGroup) {
    bSupports = true;
  } else {
    const TintGroup *ptintGroup;
    if (RegionIDToTintGroupMap.kernel.GetAt(auiRegionID, ptintGroup) && ptintGroup) {
      unsigned int uiIndex = 0xffffffff;
      for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xffffffff; ++i)
        if (FacePartCustomizationGroupsA[i] == ptintGroup)
          uiIndex = i;
      if (uiIndex < 0xffffffff) {
        BSTArray<const TintEntry *> *pentries = FacePartCustomizationGroupEntriesA[uiIndex];
        if (pentries && pentries->size)
          bSupports = ((*pentries)[0]->flags & 1) <= 0;
      }
    }
  }
  return bSupports;
}
}   // namespace ns_BGSChargenUtils_GetFacialRegionSupportsIntensity

// @f4 0x140caf370  game/misc/ChargenUtils.cpp:1081
namespace ns_BGSChargenUtils_GetMorphGroupFromBoneRegion {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr { uint32_t Key; void* Value; BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pNext; };

struct BSTDefaultScatterTable_unsigned_int_BGSCharacterMorph_Group_ptr {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pTable;

    __forceinline BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* e = &pTable[hash & (uiSize - 1)];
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
    uint8_t pad0[0x220];
    BSTDefaultScatterTable_unsigned_int_BGSCharacterMorph_Group_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint32_t auiRegionID)
{
    void* value = 0;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* e = table->table.find(auiRegionID);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BGSChargenUtils_GetMorphGroupFromBoneRegion

// @f4 0x140caf400  game/misc/ChargenUtils.cpp:553
namespace ns_BGSChargenUtils_ResetFacialBoneRegion {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSCharacterMorph
{
public:
    struct Transform
    {
        float unknown000[3];
        float unknown00c[3];
        float ClearDataComponent[3];
    };
};

class TESNPC
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int);

    void SetFacialBoneRegionTransform(unsigned int region, const BGSCharacterMorph::Transform& transform);
};

class BGSChargenUtils
{
public:
    unsigned char unknown000[0x60];
    TESNPC* pTargetNPC;
    unsigned char AddChange[0x4ad];
    uint8_t bNeedsFaceUpdate;
public:
    void ResetFacialBoneRegion(unsigned int region);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void BGSChargenUtils::ResetFacialBoneRegion(unsigned int auiID)
{
    BGSCharacterMorph::Transform kidentity;
    kidentity.unknown000[0] = NiPoint3_ZERO;
    kidentity.unknown000[1] = NiPoint3_ZERO_y;
    kidentity.unknown000[2] = NiPoint3_ZERO_z;
    kidentity.unknown00c[0] = NiPoint3_ZERO;
    kidentity.unknown00c[1] = NiPoint3_ZERO_y;
    kidentity.unknown00c[2] = NiPoint3_ZERO_z;
    kidentity.ClearDataComponent[0] = NiPoint3_ZERO;
    kidentity.ClearDataComponent[1] = NiPoint3_ZERO_y;
    kidentity.ClearDataComponent[2] = NiPoint3_ZERO_z;

    pTargetNPC->SetFacialBoneRegionTransform(auiID, kidentity);
    bNeedsFaceUpdate = 1;
    pTargetNPC->AddChange(0x800);
}
}   // namespace ns_BGSChargenUtils_ResetFacialBoneRegion

// @f4 0x140caf480  game/misc/ChargenUtils.cpp:1089
namespace ns_BGSChargenUtils_ResetFacialBoneRegions {
// src: PC_PDB_2019 0x140caf480
// BGSChargenUtils::ResetFacialBoneRegions (Game/Misc/ChargenUtils.cpp): puts every facial bone region of the target
// NPC's race (for the NPC's sex) back to the identity transform and flags the face for an update.

// src: PC_PDB_2019 (NiPoint3, reduced)
struct NiPoint3
{
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::Transform)
    struct Transform
    {
        Transform() : kPosition(NiPoint3_ZERO), kRotation(NiPoint3_ZERO), kScale(NiPoint3_ZERO) {}

        NiPoint3 kPosition;   // 00
        NiPoint3 kRotation;   // 0C
        NiPoint3 kScale;      // 18
    };
}


// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T* begin() const
    {
        T* p = 0;
        if (uiSize)
            p = pData;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (uiSize)
            p = pData + uiSize;
        return p;
    }

    T* pData;               // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (BGSFacialBoneRegion, reduced)
class BGSFacialBoneRegion
{
public:
    char unk00[0x88];
    unsigned int uiID;   // 88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData, reduced)
struct FaceRelatedData
{
    char unk00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegionsA;   // 40
};

// src: PC_PDB_2019 (TESRace, reduced)
class TESRace
{
public:
    char unk00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 698, indexed by SEX
};

// src: PC_PDB_2019 (TESNPC, reduced)
class TESNPC
{
public:
    enum
    {
        CHANGE_NPC_FACE = 0x800
    };

    virtual ~TESNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(unsigned int auiChangeFlags);   // 13 (TESForm)

    SEX GetSex();
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

    char unk08[0x1B8 - 0x08];
    TESRace* pFormRace;   // 1B8 (TESRaceForm::formRace)
};

// src: PC_PDB_2019 (BGSChargenUtils, reduced)
class BGSChargenUtils
{
public:
    void ResetFacialBoneRegions();

    char unk00[0x60];
    TESNPC* pTargetNPC;                 // 60
    char unk68[0x515 - 0x68];
    bool bNeedsFaceUpdate;              // 515
};

void BGSChargenUtils::ResetFacialBoneRegions()
{
    BGSCharacterMorph::Transform ktransform;
    TESRace* pRace = pTargetNPC->pFormRace;
    FaceRelatedData* pFaceData = pRace->pFaceRelatedData[pTargetNPC->GetSex()];
    if (pFaceData && pFaceData->pFacialBoneRegionsA)
    {
        BSTArray<BGSFacialBoneRegion*>& rRegions = *pFaceData->pFacialBoneRegionsA;
        for (BGSFacialBoneRegion** pIter = rRegions.begin(), **pLast = rRegions.end(); pIter != pLast; ++pIter)
        {
            pTargetNPC->SetFacialBoneRegionTransform((*pIter)->uiID, ktransform);
        }
    }
    pTargetNPC->AddChange(TESNPC::CHANGE_NPC_FACE);
    bNeedsFaceUpdate = true;
}
}   // namespace ns_BGSChargenUtils_ResetFacialBoneRegions

// @f4 0x140caf570  game/misc/ChargenUtils.cpp:1102
namespace ns_BGSChargenUtils_RandomizeFacialBoneRegions {
// src: PC_PDB_2019 for the iterator type; reasoned name for its current element.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : current(nullptr) {}
    explicit BSTArrayIterator(T* element) : current(element) {}

    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const
    {
        return current != other.current;
    }

private:
    T* current;
};

// src: PC_PDB_2019 for BSTArray and its iterator members.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size ? static_cast<T*>(data) + size : nullptr);
    }
};

// src: PC_PDB_2019

namespace BGSCharacterMorph {
    // src: PC_PDB_2019 for the type and reasoned names for its components.
    struct Transform {
        NiPoint3 kPosition;
        NiPoint3 kRotation;
        NiPoint3 kScale;
    };

    // src: PC_PDB_2019 for the type and reasoned names for the region data.
    class FacialBoneRegion {
    public:
        std::aligned_storage<0x88, 8>::type boneRegionData;
        unsigned int regionID;
    };

    class Group;
    struct Preset;
}

class BGSTextureSet;
class ChargenCharacterUpdateEvent;

namespace BSRandom {
    float FloatNeg1To1();  // src: PC_PDB_2019 0x141b12f30
}

// src: PC_PDB_2019 for the types and reasoned names for the face data.
class TESRace : public TESForm {
public:
    class FaceRelatedData {
    public:
        std::aligned_storage<0x40, 8>::type faceCustomizationData;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegionsA;
    };

    std::aligned_storage<0x678, 8>::type raceData;
    FaceRelatedData* pFaceRelatedData[2];
};

// src: PC_PDB_2019 for the class and member functions.
class TESNPC : public TESForm {
public:
    SEX GetSex();  // src: PC_PDB_2019 0x1405a2560
    void SetFacialBoneRegionTransform(unsigned int regionID,
                                      const BGSCharacterMorph::Transform& transform);  // src: PC_PDB_2019 0x1405b4890

    std::aligned_storage<0x198, 8>::type actorBaseData;
    TESRace* pFormRace;
};


class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
public:
    void RandomizeFacialBoneRegions();

private:
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    std::aligned_storage<48, 8>::type FacialBoneRegionAxisRemapping;
    std::aligned_storage<48, 8>::type TextureValueToFacialBoneRegionMap;
    std::aligned_storage<48, 8>::type SliderAxisMapping;
    std::aligned_storage<48, 8>::type RegionIDToMorphGroupMap;
    std::aligned_storage<48, 8>::type RegionIDToTintGroupMap;
    std::aligned_storage<48, 8>::type HeadPartTypeToRegionIDMap;
    std::aligned_storage<48, 8>::type RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*> MorphGroupsA;
    std::aligned_storage<48, 8>::type MorphPresets;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupsA;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupEntriesA;
    const void* pSkinToneCustomizationPalette;
    std::aligned_storage<24, 8>::type FaceExtraGroupsA;
    std::aligned_storage<24, 8>::type FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    std::aligned_storage<112, 8>::type kUndoData;
    std::aligned_storage<112, 8>::type kSaveData;
    std::aligned_storage<112, 8>::type DetailUndoData;
    std::aligned_storage<48, 8>::type MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140caf570
void BGSChargenUtils::RandomizeFacialBoneRegions()
{
    const NiPoint3& initial = NiPoint3_ZERO;
    BGSCharacterMorph::Transform ktransform = {
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z }
    };

    TESRace* race = pTargetNPC->pFormRace;
    TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[pTargetNPC->GetSex()];
    if (faceData && faceData->pFacialBoneRegionsA) {
        for (BGSCharacterMorph::FacialBoneRegion* region : *faceData->pFacialBoneRegionsA) {
            ktransform.kPosition.x = BSRandom::FloatNeg1To1();
            ktransform.kPosition.y = BSRandom::FloatNeg1To1();
            ktransform.kPosition.z = BSRandom::FloatNeg1To1();
            ktransform.kRotation.x = BSRandom::FloatNeg1To1();
            ktransform.kRotation.y = BSRandom::FloatNeg1To1();
            ktransform.kRotation.z = BSRandom::FloatNeg1To1();
            ktransform.kScale.x = ktransform.kScale.y = ktransform.kScale.z = BSRandom::FloatNeg1To1();
            pTargetNPC->SetFacialBoneRegionTransform(region->regionID, ktransform);
        }
    }

    pTargetNPC->AddChange(0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace ns_BGSChargenUtils_RandomizeFacialBoneRegions

// @f4 0x140caf6d0  game/misc/ChargenUtils.cpp:1123
void TESNPC_ResetMorphSliderValues(TESNPC*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void BGSChargenUtils_ResetFacialMorphSliders(BGSChargenUtils* self)
{
    TESNPC* value1 = self->pTargetNPC;
    TESNPC_ResetMorphSliderValues(value1);
    self->bNeedsFullUpdate = true;
}

// @f4 0x140caf700  game/misc/ChargenUtils.cpp:1131
namespace ns_BGSChargenUtils_RandomizeFacialMorphSliders {
// BGSChargenUtils::RandomizeFacialMorphSliders: resets the target NPC's morph sliders, then gives every slider of
// every morph group a random value and applies one random preset of each group.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
    float FloatNeg1To1();
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

namespace BGSCharacterMorph
{
    class Group
    {
    public:
        const BSTArray<unsigned int, BSTArrayHeapAllocator>& QSliderIDs() const { return *reinterpret_cast<const BSTArray<unsigned int, BSTArrayHeapAllocator>*>(this + 0x20); }
    };

    class Preset
    {
    public:
        unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x1c); }
    private:
        char cBytes[0x20];
    };
}

typedef BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetArray;

// The presets of each morph group (a BSTHashMap: capacity +4, end marker +0x10, entries +0x20 of the table at +8).
class PresetMap
{
public:
    struct Entry
    {
        const BGSCharacterMorph::Group* pKey;   // 00
        PresetArray* pValue;                    // 08
        Entry* pNext;                           // 10
    };

    unsigned int QCapacity() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0xc); }
    Entry* QSentinel() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x18); }
    Entry* QEntries() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x28); }

    const Entry* Find(const BGSCharacterMorph::Group* apKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (QEntries())
        {
            const Entry* pEntry = &QEntries()[auiHash & (QCapacity() - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != QSentinel());
            }
        }
        return pFound;
    }

    bool GetValue(const BGSCharacterMorph::Group* apKey, PresetArray*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const Entry* pEntry = Find(apKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            arpValue = pEntry->pValue;
        return bFound;
    }
};

class TESNPC
{
public:
    void ResetMorphSliderValues();
    void SetMorphSliderValue(unsigned int auiID, float afValue);
};

class BGSChargenUtils
{
public:
    void RandomizeFacialMorphSliders();

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>& QMorphGroups() const { return *reinterpret_cast<const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>*>(this + 0x2d8); }
    const PresetMap& QMorphPresets() const { return *reinterpret_cast<const PresetMap*>(reinterpret_cast<const char*>(this) + 0x2f0); }
    bool& QNeedsFullUpdate() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x518); }
};

// src: PC_PDB_2019 0x140caf700
void BGSChargenUtils::RandomizeFacialMorphSliders()
{
    QTargetNPC()->ResetMorphSliderValues();
    QNeedsFullUpdate() = true;
    typedef BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::const_iterator GroupIt;
    for (GroupIt itGroup = QMorphGroups().begin(), itGroupEnd = QMorphGroups().end(); itGroup != itGroupEnd; ++itGroup)
    {
        const BGSCharacterMorph::Group* pGroup = *itGroup;
        typedef BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator SliderIt;
        for (SliderIt it = pGroup->QSliderIDs().begin(), itEnd = pGroup->QSliderIDs().end(); it != itEnd; ++it)
        {
            unsigned int uislider = *it;
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uislider, fValue);
        }
        PresetArray* ppresetsA;
        if (QMorphPresets().GetValue(pGroup, ppresetsA))
        {
            unsigned int uiID = (*ppresetsA)[BSRandom::UnsignedInt(0, ppresetsA->size) - 1].QID();
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uiID, fValue);
        }
    }
    QNeedsFullUpdate() = true;
}
}   // namespace ns_BGSChargenUtils_RandomizeFacialMorphSliders

// @f4 0x140caf880  game/misc/ChargenUtils.cpp:1154
namespace ns_BGSChargenUtils_GetSkinToneColorCount {
struct BGSChargenUtils {
    char m_pad_0x0[0x350];
    char* pSkinToneCustomizationPalette;
    int GetSkinToneColorCount();
};

int BGSChargenUtils::GetSkinToneColorCount() { return pSkinToneCustomizationPalette ? *(int*)(pSkinToneCustomizationPalette + 0x40) : 0; }
}   // namespace ns_BGSChargenUtils_GetSkinToneColorCount

// @f4 0x140caf8a0  game/misc/ChargenUtils.cpp:1161
struct BGSChargenUtils_GetSkinToneColor_Entry
{
    void*   pColor;
    uint8_t unk08[0x10];
};

struct BGSChargenUtils_GetSkinToneColor_Data
{
    uint8_t              unk00[0x30];
    BGSChargenUtils_GetSkinToneColor_Entry* ColorValuesA_pBuffer; // 0x30
    uint8_t              unk38[8];
    uint32_t             ColorValuesA_iSize;   // 0x40
};

// Reasoned: the value of an entry of the data (0x350), none when out of range.
struct BGSChargenUtils_GetSkinToneColor_Object
{
    void* BGSChargenUtils_GetSkinToneColor(uint32_t index) const;

    uint8_t             unk00[0x350];
    BGSChargenUtils_GetSkinToneColor_Data* pSkinToneCustomizationPalette; // 0x350
};

void* BGSChargenUtils_GetSkinToneColor_Object::BGSChargenUtils_GetSkinToneColor(uint32_t index) const
{
    if (pSkinToneCustomizationPalette && index < pSkinToneCustomizationPalette->ColorValuesA_iSize)
        return pSkinToneCustomizationPalette->ColorValuesA_pBuffer[index].pColor;
    return NULL;
}

// @f4 0x140caf8d0  game/misc/ChargenUtils.cpp:1171
namespace ns_BGSChargenUtils_GetSkinToneColorIndex {
__int64 BGSCharacterTint_Entries_GetEntryByID(__int64, int);

int BGSChargenUtils_GetSkinToneColorIndex(__int64 obj)
{
    __int64 ptr;
    unsigned int uiindex;
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int uicolor;
    __int64 value5;
    unsigned int uinumColors;
    __int64 ptr4;
    unsigned int value7;
    ptr = *(__int64 *)&((fields::BGSChargenUtils *)obj)->pSkinToneCustomizationPalette;
    uiindex = value | -1;
    if (ptr != 0) {
        value2 = *(unsigned short*)(ptr + 0x1c);
        value3 = *(__int64*)((char*)*(__int64 *)&((fields::BGSChargenUtils *)obj)->pTargetNPC + 0x300);
        if (value3 == 0) goto done;
        ptr2 = BGSCharacterTint_Entries_GetEntryByID(value3, value2);
        if (ptr2 == 0) goto done;
        ptr3 = *(__int64 *)&((fields::BGSChargenUtils *)obj)->pSkinToneCustomizationPalette;
        uicolor = *(int*)(ptr2 + 0x18);
        value5 = 0;
        uinumColors = *(int*)(ptr3 + 0x40);
        again:
        if ((unsigned int)value5 < uinumColors) {
            ptr4 = *(__int64*)((char*)*(__int64*)(ptr3 + 0x30) + (value5 + (value5 << 1)) * 8);
            if (ptr4 != 0) {
                if ((*(unsigned char*)(ptr4 + 0x40) & 2) != 0) {
                    value7 = 0;
                } else {
                    value7 = *(int*)(ptr4 + 0x30);
                }
                uiindex = value7 == uicolor ? (unsigned int)value5 : uiindex;
            }
            value5 = (unsigned int)value5 + 1;
            if (uiindex == -1) goto again;
        }
    }
    return uiindex;
    done:
    return (unsigned int)*(int*)((char*)*(__int64 *)&((fields::BGSChargenUtils *)obj)->pSkinToneCustomizationPalette + 0x28);
}
}   // namespace ns_BGSChargenUtils_GetSkinToneColorIndex

// @f4 0x140caf980  game/misc/ChargenUtils.cpp:1203
namespace ns_BGSChargenUtils_SetSkinToneColorIndex {
extern void* TESObjectREFR_pPlayerRefr;


template <class T>
class BSTArray
{
public:
    T* pData;
    void* pAllocator;
    unsigned int uiCount;
    unsigned int uiCapacity;
};

namespace BGSCharacterTint {

class Entry;

class Entries : public BSTArray<Entry*>
{
public:
    Entry* GetEntryByID(unsigned short auiID) const;
};

class Entry
{
public:
    void* pVTable;
    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

} // namespace BGSCharacterTint

void BGSCharacterTint_Entries_CopyFrom(BSTArray<BGSCharacterTint::Entry*>* apDestination, BSTArray<BGSCharacterTint::Entry*>* apSource);

namespace BGSCharacterTint {
namespace Template {

class PaletteEntry
{
public:
    char reserved30[0x30];
    unsigned int uiValue;
    char reserved34[0xc];
    unsigned char ucFlags;
};

struct ColorValue
{
    PaletteEntry* pColor;
    float fValue;
    unsigned int eBlendOp;
    unsigned short usSwatchID;
    unsigned short reserved16;
};

class Palette
{
public:
    char reserved00[0x1c];
    unsigned short usUniqueID;
    char reserved1e[0x12];
    ColorValue* ColorValuesA_pBuffer;
    char reserved38[8];
    unsigned int ColorValuesA_iSize;
    char reserved44[4];
};

} // namespace Template
} // namespace BGSCharacterTint

struct PlayerCharacterData
{
    char reserved[0xd00];
    BGSCharacterTint::Entries* pTintEntries;
};

extern PlayerCharacterData* volatile pPlayer;

class TESNPC
{
public:
    virtual void resize0() = 0;
    virtual void resize1() = 0;
    virtual void resize2() = 0;
    virtual void resize3() = 0;
    virtual void resize4() = 0;
    virtual void resize5() = 0;
    virtual void resize6() = 0;
    virtual void resize7() = 0;
    virtual void resize8() = 0;
    virtual void resize9() = 0;
    virtual void resize10() = 0;
    virtual void resize11() = 0;
    virtual void resize12() = 0;
    virtual bool AddChange(unsigned int auiFlags) = 0;

    void SetTintingData(unsigned short auiID, float afValue, unsigned int auiExtra);

    char reserved08[0x2f8];
    BGSCharacterTint::Entries* pTintingData;
    char reserved308[0x4f8];
};

void PlayerCharacter_FreeTintingData();

class BGSChargenUtils
{
public:
    void SetSkinToneColorIndex(unsigned int auiIndex);

    char reserved08[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char reserved68[0x2e8];
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char reserved358[0x1bc];
    bool bNeedsCustomizationUpdate;
    char reserved515[0x33];
};

// src: PC_PDB_2019 0x140caf980
void BGSChargenUtils::SetSkinToneColorIndex(unsigned int auiIndex)
{
    const BGSCharacterTint::Template::Palette* pPalette = pSkinToneCustomizationPalette;
    if (!pPalette || auiIndex >= pPalette->ColorValuesA_iSize)
        return;

    const BGSCharacterTint::Template::PaletteEntry* pPaletteEntry = pPalette->ColorValuesA_pBuffer[auiIndex].pColor;
    unsigned int uiExtra;
    if (pPaletteEntry && !(pPaletteEntry->ucFlags & 2))
        uiExtra = pPaletteEntry->uiValue;
    else
        uiExtra = 0;

    const unsigned short usid = pPalette->usUniqueID;

    BGSCharacterTint::Entries* ptintingData;
    if (&rTargetActor == TESObjectREFR_pPlayerRefr)
        ptintingData = pPlayer->pTintEntries;
    else
        ptintingData = pTargetNPC->pTintingData;

    BGSCharacterTint::Entry* pskinTone = ptintingData ? ptintingData->GetEntryByID(usid) : 0;
    float fvalue = pskinTone ? static_cast<float>(pskinTone->cTintingValue) * 0.01f : 1.0f;

    pTargetNPC->SetTintingData(usid, fvalue, uiExtra);

    if (&rTargetActor == TESObjectREFR_pPlayerRefr)
    {
        TESNPC* pNPC = pTargetNPC;
        PlayerCharacterData* pPlayerData = pPlayer;
        pNPC->pTintingData ? BGSCharacterTint_Entries_CopyFrom(pPlayerData->pTintEntries, pNPC->pTintingData) : PlayerCharacter_FreeTintingData();
    }

    pTargetNPC->AddChange(0x800);
    bNeedsCustomizationUpdate = true;
}
}   // namespace ns_BGSChargenUtils_SetSkinToneColorIndex

// @f4 0x140cafaa0  game/misc/ChargenUtils.cpp:1232
namespace ns_BGSChargenUtils_SetSkinToneValue {
namespace BGSCharacterTint {

struct Entry {
    char pad0[0x18];
    unsigned int uiTintValue;
};

namespace Template {

struct ColorValue {
    char pad0[0x30];
    unsigned int uiValue;
    char pad1[0x0C];
    unsigned char uiFlags;
};

struct PaletteColor {
    ColorValue* pColor;
    uint32_t parameters[4];
};

struct Palette {
    char pad0[0x1C];
    unsigned short usUniqueID;
    char pad1[0x0A];
    unsigned int uiDefaultIndex;
    char pad2[0x04];
    PaletteColor* ColorValuesA_pBuffer;
};

} // namespace Template
} // namespace BGSCharacterTint

struct TESNPC {
    virtual void slot00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange(unsigned int uiFlags) = 0;

    char pad0[0x2F8];
    void* pTintingData;
};

struct PlayerCharacter {
    char pad0[0xD00];
    void* pTintingData;
};

struct BGSChargenUtils {
    char pad0[0x58];
    void* rTargetActor;
    TESNPC* pTargetNPC;
    char pad1[0x350 - 0x68];
    BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char pad2[0x514 - 0x358];
    bool bNeedsCustomizationUpdate;

    void SetSkinToneValue(float afValue);
};

extern "C" {
class TESObjectREFR;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

void BGSCharacterTint_Entries_CopyFrom(void* pDestination, void* pSource);
BGSCharacterTint::Entry* BGSCharacterTint_Entries_GetEntryByID(void* pEntries, unsigned short usUniqueID);
void TESNPC_SetTintingData(TESNPC* pNPC, unsigned short usUniqueID, float afValue, unsigned int uiValue);
void PlayerCharacter_FreeTintingData(PlayerCharacter* pPlayer);
}

void BGSChargenUtils::SetSkinToneValue(float afValue) // src: PC_PDB_2019 0x140cafaa0
{
    if (pSkinToneCustomizationPalette != nullptr)
    {
        unsigned short usid = pSkinToneCustomizationPalette->usUniqueID;

        void* ptintingData;
        if (rTargetActor == TESObjectREFR_pPlayerRefr)
            ptintingData = pPlayer_2->pTintingData;
        else
            ptintingData = pTargetNPC->pTintingData;

        unsigned int uiTintValue;
        BGSCharacterTint::Entry* pskinTone;
        if (ptintingData != nullptr && (pskinTone = BGSCharacterTint_Entries_GetEntryByID(ptintingData, usid)) != nullptr)
        {
            uiTintValue = pskinTone->uiTintValue;
        }
        else
        {
            BGSCharacterTint::Template::ColorValue* pColor =
                pSkinToneCustomizationPalette->ColorValuesA_pBuffer[pSkinToneCustomizationPalette->uiDefaultIndex].pColor;
            if ((pColor->uiFlags & 2) != 0)
                uiTintValue = 0;
            else
                uiTintValue = pColor->uiValue;
        }

        TESNPC_SetTintingData(pTargetNPC, usid, afValue, uiTintValue);

        if (rTargetActor == TESObjectREFR_pPlayerRefr)
        {
            void* pTargetTint = pTargetNPC->pTintingData;
            if (pTargetTint != nullptr)
                BGSCharacterTint_Entries_CopyFrom(pPlayer_2->pTintingData, pTargetTint);
            else
                PlayerCharacter_FreeTintingData(pPlayer_2);
        }

        pTargetNPC->AddChange(0x800);
        bNeedsCustomizationUpdate = true;
    }
}
}   // namespace ns_BGSChargenUtils_SetSkinToneValue

// @f4 0x140cafbc0  game/misc/ChargenUtils.cpp:1267
namespace ns_BGSChargenUtils_GetFacePartCustomizationGroupName {
uint64_t BGSLocalizedString_QString(uint64_t);

uint64_t BGSChargenUtils_GetFacePartCustomizationGroupName(layout::BGSChargenUtils* self, uint64_t auiGroupIndex)
{
    const uint32_t value1 = self->FacePartCustomizationGroupsA.iSize;
    if (!(static_cast<uint32_t>(auiGroupIndex) >= value1)) {
        const uint64_t value2 = reinterpret_cast<uint64_t>(self->FacePartCustomizationGroupsA.pBuffer);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiGroupIndex)) * 8));
        return BGSLocalizedString_QString(value3);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_BGSChargenUtils_GetFacePartCustomizationGroupName

// @f4 0x140cafbf0  game/misc/ChargenUtils.cpp:1299
uint32_t BGSChargenUtils_GetFacePartCustomizationEntryCount(layout::BGSChargenUtils* self, uint64_t auiGroupIndex)
{
    const uint32_t value1 = self->FacePartCustomizationGroupEntriesA.iSize;
    if (!(static_cast<uint32_t>(auiGroupIndex) >= value1)) {
        const uint64_t value2 = reinterpret_cast<uint64_t>(self->FacePartCustomizationGroupEntriesA.pBuffer);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiGroupIndex)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        return value4;
    }
    return 0;
}

// @f4 0x140cafc20  game/misc/ChargenUtils.cpp:1314
namespace ns_BGSChargenUtils_GetFacePartCustomizationEntryName {
// One element of a row: its identifier sits at +0x8.
struct BGSCharacterTint_Template_Entry {
    uint64_t unk00;
    void* Name;
};

// A row of entry pointers: the element array at +0x0, the element count at +0x10.
struct BSTArray_BGSCharacterTint_Template_Entry_ptr {
    BGSCharacterTint_Template_Entry** pBuffer;
    uint8_t unk08[8];
    uint32_t iSize;
};

// The table: the row array at +0x338, the row count at +0x348.
struct BGSChargenUtils {
    uint8_t unk000[0x338];
    BSTArray_BGSCharacterTint_Template_Entry_ptr** FacePartCustomizationGroupEntriesA_pBuffer;
    uint8_t unk340[8];
    uint32_t FacePartCustomizationGroupEntriesA_iSize;
    const char* GetFacePartCustomizationEntryName(uint32_t rowIndex, uint32_t entryIndex);
};
const char* BGSLocalizedString_QString(const void* id);

const char* BGSChargenUtils::GetFacePartCustomizationEntryName(uint32_t auiGroupIndex, uint32_t auiEntryIndex) {
    if (auiGroupIndex < FacePartCustomizationGroupEntriesA_iSize) {
        BSTArray_BGSCharacterTint_Template_Entry_ptr* row = FacePartCustomizationGroupEntriesA_pBuffer[auiGroupIndex];
        if (auiEntryIndex < row->iSize) {
            BGSCharacterTint_Template_Entry* entry = row->pBuffer[auiEntryIndex];
            if (entry != nullptr) {
                return BGSLocalizedString_QString(&entry->Name);
            }
        }
    }
    return nullptr;
}
}   // namespace ns_BGSChargenUtils_GetFacePartCustomizationEntryName

// @f4 0x140cafc60  game/misc/ChargenUtils.cpp:1329
uint32_t BGSChargenUtils_GetFacePartCustomizationEntrySlot(layout::BGSChargenUtils* self, uint64_t auiGroupIndex, uint64_t auiEntryIndex)
{
    const uint32_t value1 = self->FacePartCustomizationGroupEntriesA.iSize;
    if (!(static_cast<uint32_t>(auiGroupIndex) >= value1)) {
        const uint64_t value2 = reinterpret_cast<uint64_t>(self->FacePartCustomizationGroupEntriesA.pBuffer);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiGroupIndex)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        if (!(static_cast<uint32_t>(auiEntryIndex) >= value4)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + (static_cast<uint64_t>(static_cast<uint32_t>(auiEntryIndex)) * 8));
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x18);
                return value7;
            }
            return BGSCharacterTint::Slot_Count;
        }
        return BGSCharacterTint::Slot_Count;
    }
    return BGSCharacterTint::Slot_Count;
}

// @f4 0x140cafca0  game/misc/ChargenUtils.cpp:1430
namespace ns_BGSChargenUtils_GetFacePartCustomizationGroupIndexFromBoneRegion {
// src: PC_PDB_2019 0x140cafca0
// Game/Misc/ChargenUtils.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
};


class TESNPC;
class BGSTextureSet;
class BGSHeadPart
{
public:
    enum HeadPartType
    {
    };
};

namespace BGSCharacterMorph
{
    class Group;
    struct Preset;
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group;
        class Entry;
        class Palette;
    }
}

namespace LooksMenuEvent
{
    enum EventType
    {
    };
}

struct ChargenCharacterUpdateEvent;

// Members after FacePartCustomizationGroupEntriesA are not modelled.
class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    struct AxisRemappingData;

    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    BSTHashMap<unsigned int, const BGSCharacterMorph::Group*, BSTDefaultScatterTable> RegionIDToMorphGroupMap;
    BSTHashMap<unsigned int, const BGSCharacterTint::Template::Group*, BSTDefaultScatterTable> RegionIDToTintGroupMap;
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;
    BSTHashMap<unsigned int, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    BSTHashMap<const BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> MorphPresets;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;
};

unsigned int BGSChargenUtils::GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const
{
    const BGSCharacterTint::Template::Group* pGroup = 0;
    RegionIDToTintGroupMap.GetValue(aRegionID, pGroup);
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (FacePartCustomizationGroupsA[i] == pGroup)
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace ns_BGSChargenUtils_GetFacePartCustomizationGroupIndexFromBoneRegion

// @f4 0x140cafd70  game/misc/ChargenUtils.cpp:1344
namespace ns_BGSChargenUtils_GetFacePartCustomizationEntryValue {
// A refcounted element with a virtual value accessor.  src: reasoned name
class Entry
{
public:
    virtual void Slot0();          // 0x00
    virtual float GetDefaultValue();      // 0x08

    uint8_t m_auUnk008[0x14];      // 0x08
    uint16_t usUniqueID;             // 0x1c
};

// One level of the element array.  src: reasoned name
struct BSTArray_BGSCharacterTint_Template_Entry_ptr
{
    Entry** pBuffer;        // 0x00
    uint8_t m_auUnk008[8];         // 0x08
    uint32_t iSize;            // 0x10
};

// The inner object with the lookup table at 0x300.  src: reasoned name
struct TESNPC
{
    uint8_t m_auUnk000[0x300];
    void* pTintingData;                // 0x300
};

// The outer object with the levels and the inner pointer.  src: reasoned name
struct BGSChargenUtils
{
    uint8_t m_auUnk000[0x60];
    TESNPC* pTargetNPC;         // 0x60
    uint8_t m_auUnk068[0x2d0];
    BSTArray_BGSCharacterTint_Template_Entry_ptr** FacePartCustomizationGroupEntriesA_pBuffer;     // 0x338
    uint8_t m_auUnk340[8];         // 0x340
    uint32_t FacePartCustomizationGroupEntriesA_iSize;       // 0x348
    float GetFacePartCustomizationEntryValue(uint32_t iLevel, uint32_t iIndex);
};

// Looks up a record by the element's word key.  src: reasoned name
extern "C" void* BGSCharacterTint_Entries_GetEntryByID(void* pTable, uint16_t uiKey);

// The scale applied to the looked-up byte.  src: reasoned name

// Returns the element's scaled value or its virtual fallback.  src: reasoned name
float BGSChargenUtils::GetFacePartCustomizationEntryValue(uint32_t auiGroupIndex, uint32_t auiEntryIndex)
{
    if (auiGroupIndex >= FacePartCustomizationGroupEntriesA_iSize ||
        auiEntryIndex >= FacePartCustomizationGroupEntriesA_pBuffer[auiGroupIndex]->iSize)
        return 0.0f;

    BSTArray_BGSCharacterTint_Template_Entry_ptr* pLevel = FacePartCustomizationGroupEntriesA_pBuffer[auiGroupIndex];
    Entry* pElement = pLevel->pBuffer[auiEntryIndex];
    if (pElement != NULL)
    {
        void* pTable = pTargetNPC->pTintingData;
        if (pTable != NULL)
        {
            void* pentry = BGSCharacterTint_Entries_GetEntryByID(pTable, pElement->usUniqueID);
            if (pentry != NULL)
                return (float)*(uint8_t*)((char*)pentry + 0x12) * 0.01f;
        }

        return pElement->GetDefaultValue();
    }
    return 0.0f;
}
}   // namespace ns_BGSChargenUtils_GetFacePartCustomizationEntryValue

// @f4 0x140cafe10  game/misc/ChargenUtils.cpp:1395
namespace ns_BGSChargenUtils_SetFacePartCustomizationEntryValue {
// src: PC_PDB_2019 0x140cafe10

namespace BGSCharacterTint {

enum EntryType { EntryType_Unknown = 0 };
enum EntrySlot { EntrySlot_Unknown = 0 };

class Entry {
public:
    char pad0[0x18];
    unsigned int value;
    unsigned short id;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short) const;
};

EntryType GetEntryType(EntrySlot);

} // namespace BGSCharacterTint

struct ValueItem {
    char pad0[0x30];
    unsigned int value;
    char pad1[0x0c];
    unsigned int flags;
};

struct CustomizationEntry {
    char pad0[0x18];
    BGSCharacterTint::EntrySlot eSlot;
    unsigned short usUniqueID;
    char pad2[0x0a];
    unsigned int arrayIndex;
    ValueItem** values;
    char pad3[0x08];
    unsigned int flags;
};

class TESNPC {
public:
    char pad0[0x300];
    BGSCharacterTint::Entries* pTintingData;
    void SetTintingData(unsigned short, float, unsigned int);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
public:
    void SetTintingData(unsigned short, float, unsigned int);
};

extern "C" PlayerCharacter* pPlayer;

struct BSTArray_BGSCharacterTint_Template_Entry_ptr {
    void* pBuffer;
    char pad0[8];
    unsigned int iSize;
};

class BGSChargenUtils {
    char pad0[0x60];
    TESNPC* pTargetNPC;
    char pad1[0x2d0];
    BSTArray_BGSCharacterTint_Template_Entry_ptr** pGroups;
    char pad2[8];
    unsigned int groupCount;
    char pad3[0x1c8];
    bool bNeedsFaceUpdate;
public:
    void SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
        unsigned int auiEntryIndex, float afValue);
};

void BGSChargenUtils::SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
    unsigned int auiEntryIndex, float afValue)
{
    if (auiGroupIndex >= groupCount)
        return;

    BSTArray_BGSCharacterTint_Template_Entry_ptr* group = pGroups[auiGroupIndex];
    if (auiEntryIndex >= group->iSize)
        return;

    CustomizationEntry* entry = ((CustomizationEntry**)group->pBuffer)[auiEntryIndex];
    if (!entry)
        return;

    BGSCharacterTint::Entries* entries = pTargetNPC->pTintingData;
    BGSCharacterTint::Entry* tintEntry;
    if (entries)
        tintEntry = entries->GetEntryByID(entry->usUniqueID);
    else
        tintEntry = 0;

    unsigned int uicolor = 0xffffffff;
    if (BGSCharacterTint::GetEntryType(entry->eSlot) == ::BGSCharacterTint::Type_Palette
        && afValue > 0.0f) {
        if (tintEntry)
            uicolor = tintEntry->value;
        else if (entry->flags) {
            size_t index = entry->arrayIndex;
            ValueItem* item = entry->values[index * 3];
            if (item->flags & 2)
                uicolor = 0;
            else
                uicolor = item->value;
        }
    }

    if (pPlayer->GetNPC() == pTargetNPC)
        pPlayer->SetTintingData(entry->usUniqueID, afValue, uicolor);
    pTargetNPC->SetTintingData(entry->usUniqueID, afValue, uicolor);

    ((::TESNPC *)pTargetNPC)->AddChange(0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace ns_BGSChargenUtils_SetFacePartCustomizationEntryValue

// @f4 0x140caff40  game/misc/ChargenUtils.cpp:1366
namespace ns_BGSChargenUtils_GetActiveFacePartCustomizationEntry {
class Actor;
class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
class TESFile;
class TESForm;
class TESNPC;
struct ChargenCharacterUpdateEvent;

namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSCharacterMorph
{
    struct Group;
}

namespace BGSCharacterTint
{
    class Entries;
    class Entry;

    enum EntrySlot
    {
        Slot_Masks_Start = 0,
        Slot_ForeheadMask = 0,
        Slot_EyesMask = 1,
        Slot_NoseMask = 2,
        Slot_EarsMask = 3,
        Slot_CheeksMask = 4,
        Slot_MouthMask = 5,
        Slot_NeckMask = 6,
        Slot_Palettes_Start = 7,
        Slot_LipColor = 7,
        Slot_CheekColor = 8,
        Slot_Eyeliner = 9,
        Slot_EyeSocketUpper = 10,
        Slot_EyeSocketLower = 11,
        Slot_SkinTone = 12,
        Slot_Paint = 13,
        Slot_Laugh_Lines = 14,
        Slot_Cheek_Color_Lower = 15,
        Slot_Nose = 0x10,
        Slot_Chin = 0x11,
        Slot_Neck = 0x12,
        Slot_Forehead = 0x13,
        Slot_Dirt = 0x14,
        Slot_Textures_Start = 0x15,
        Slot_Scars = 0x15,
        Slot_FaceDetail = 0x16,
        Slot_Brow = 0x17,
        Slot_Wrinkles = 0x18,
        Slot_Beard = 0x19,
        Slot_Count = 0x1a
    };

    namespace Template
    {
        class Entry;
        class Group;
        class Palette;
    }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual bool GetIsIdentical(const Entry& arOther) const;
        virtual void CopyData(const Entry& arCopy);
        virtual void SetFromTemplateDefault(const Template::Entry& arEntry);
        virtual bool GetMatchesTemplateDefault(const Entry& arEntry) const;
        virtual unsigned int GetType() const = 0;
        virtual void LoadFromImpl(BSStreamer::ScrapStreamer& arStreamer);

        float GetValue() const { return cTintingValue * 0.01f; }

        Template::Entry* pTemplate;
        const unsigned short usIDLink;
        unsigned char cTintingValue;
        unsigned char pad13[0x5];
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;

        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };

    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual float GetDefaultValue() const;
            virtual void InitItem(TESForm* apOwner);
            virtual void CopyData(const Entry& arCopy);
            virtual void LoadImpl(TESFile* apFile) = 0;

            unsigned short QID() const { return usUniqueID; }

            void* Name;
            void* ChargenConditions;
            BGSCharacterTint::EntrySlot eSlot;
            const unsigned short usUniqueID;
            unsigned char cFlags;
            unsigned char pad1F;
        };
    }
}

class TESNPC
{
public:
    uint64_t unk000[0x60];
    BGSCharacterTint::Entries* pTintingData;
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    unsigned int GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const
    {
        unsigned int uiEntryCount = 0;
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            uiEntryCount = ppGroups[auiGroupIndex]->size;
        }
        return uiEntryCount;
    }

    bool GetFacePartCustomizationTemplateEntry(
        unsigned int auiGroupIndex,
        unsigned int auiEntryIndex,
        const BGSCharacterTint::Template::Entry*& arpOut) const
    {
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* pEntries =
                ppGroups[auiGroupIndex];
            if (auiEntryIndex < pEntries->size)
            {
                const BGSCharacterTint::Template::Entry* const* ppEntries =
                    static_cast<const BGSCharacterTint::Template::Entry* const*>(pEntries->data);
                arpOut = ppEntries[auiEntryIndex];
                return arpOut != 0;
            }
        }
        return false;
    }

    unsigned int GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex);

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    uint64_t FacialBoneRegionAxisRemapping[6];
    uint64_t TextureValueToFacialBoneRegionMap[6];
    uint64_t SliderAxisMapping[6];
    uint64_t RegionIDToMorphGroupMap[6];
    uint64_t RegionIDToTintGroupMap[6];
    uint64_t HeadPartTypeToRegionIDMap[6];
    uint64_t RegionIDToEventTypeMap[6];
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    uint64_t MorphPresets[6];
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FacePartCustomizationGroupEntriesA;
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FaceExtraGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    uint64_t kUndoData[14];
    uint64_t kSaveData[14];
    uint64_t DetailUndoData[14];
    uint64_t MorphSliderDeltas[6];
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
    bool bNeedsFullUpdate;
    bool bPlayableOnly;
    uint64_t CharacterCustomizationTextureArraysHandles[4];
    void* spCustomizationData;
};

// src: PC_PDB_2019 0x140caff40
unsigned int BGSChargenUtils::GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex)
{
    unsigned int uiActiveIndex = 0xffffffff;
    unsigned int raceDefault = 0xffffffff;
    unsigned int uiEntryCount = GetFacePartCustomizationEntryCount(aGroupIndex);
    for (unsigned int i = 0; i < uiEntryCount && uiActiveIndex == 0xffffffff; ++i)
    {
        const BGSCharacterTint::Template::Entry* pEntry = 0;
        if (GetFacePartCustomizationTemplateEntry(aGroupIndex, i, pEntry))
        {
            BGSCharacterTint::Entries* pTints = pTargetNPC->pTintingData;
            BGSCharacterTint::Entry* pTintEntry = pTints ? pTints->GetEntryByID(pEntry->QID()) : 0;
            if (pTintEntry && pTintEntry->GetValue() > 0.0f)
                uiActiveIndex = i;
            else if (pEntry->GetDefaultValue() > 0.0f)
                raceDefault = i;
        }
    }
    return uiActiveIndex < 0xffffffff ? uiActiveIndex : raceDefault;
}
}   // namespace ns_BGSChargenUtils_GetActiveFacePartCustomizationEntry

// @f4 0x140cb0060  game/misc/ChargenUtils.cpp:1506
struct C {
    long long mLock;
    long long pSinksA_pBuffer;
    long long unk10;
    long long unk18;
    long long pPendingRegistersA_pBuffer;
    long long unk28;
    long long unk30;
    long long pPendingUnregistersA_pBuffer;
    long long unk40;
    long long unk48;
    long long unk50;
    long long rTargetActor;
    long long pTargetNPC;
    long long pCacheNPC;
    long long pCharacterPresetsA;
    long long HairColorsA_pBuffer;
    long long unk80;
    long long unk88;
    long long pComplexionsA;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long FacialBoneRegionAxisRemapping_pTerminator;
    long long unk1a8;
    long long FacialBoneRegionAxisRemapping_pTable;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long TextureValueToFacialBoneRegionMap_pTerminator;
    long long unk1d8;
    long long TextureValueToFacialBoneRegionMap_pTable;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long SliderAxisMapping_pTerminator;
    long long unk208;
    long long SliderAxisMapping_pTable;
    long long unk218;
    long long unk220;
    long long unk228;
    long long RegionIDToMorphGroupMap_pTerminator;
    long long unk238;
    long long RegionIDToMorphGroupMap_pTable;
    long long unk248;
    long long unk250;
    long long unk258;
    long long RegionIDToTintGroupMap_pTerminator;
    long long unk268;
    long long RegionIDToTintGroupMap_pTable;
    long long unk278;
    long long unk280;
    long long unk288;
    long long HeadPartTypeToRegionIDMap_pTerminator;
    long long unk298;
    long long HeadPartTypeToRegionIDMap_pTable;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long RegionIDToEventTypeMap_pTerminator;
    long long unk2c8;
    long long RegionIDToEventTypeMap_pTable;
    long long MorphGroupsA_pBuffer;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long MorphPresets_pTerminator;
    long long unk310;
    long long MorphPresets_pTable;
    long long FacePartCustomizationGroupsA_pBuffer;
    long long unk328;
    long long unk330;
    long long FacePartCustomizationGroupEntriesA_pBuffer;
    long long unk340;
    long long unk348;
    long long pSkinToneCustomizationPalette;
    long long FaceExtraGroupsA_pBuffer;
    long long unk360;
    long long unk368;
    long long FaceExtraEntriesA_pBuffer;
    long long unk378;
    unsigned int FaceExtraEntriesA_iSize;
};

unsigned int BGSChargenUtils_GetFaceExtraGroupCount(C* self)
{
    return self->FaceExtraEntriesA_iSize;
}

// @f4 0x140cb0070  game/misc/ChargenUtils.cpp:1514
namespace ns_BGSChargenUtils_GetFaceExtraGroupName {
struct BGSChargenUtils
{
    uint8_t unk00[0x358];
    uint64_t* FaceExtraGroupsA_pBuffer;
    uint8_t unk358[8];
    uint32_t FaceExtraGroupsA_iSize;
};

extern "C" {
    extern const char* BGSLocalizedString_QString(const void* str);
}

extern "C" const char* BGSChargenUtils_GetFaceExtraGroupName(const BGSChargenUtils* self, uint32_t aGroupIndex)
{
    if (aGroupIndex < self->FaceExtraGroupsA_iSize)
    {
        void* item = (void*)self->FaceExtraGroupsA_pBuffer[aGroupIndex];
        return BGSLocalizedString_QString(item);
    }

    return nullptr;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraGroupName

// @f4 0x140cb00a0  game/misc/ChargenUtils.cpp:1520
namespace ns_BGSChargenUtils_GetFaceExtraCount {
struct BGSChargenUtils
{
    uint8_t unk00[0x368];
    uint32_t FaceExtraGroupsA_iSize;
    uint8_t unk36c[4];
    uint64_t* FaceExtraEntriesA_pBuffer;
};

struct DataItem
{
    uint8_t unk00[0x10];
    uint32_t value;
};

extern "C" uint32_t BGSChargenUtils_GetFaceExtraCount(const BGSChargenUtils* self, uint32_t aGroupIndex)
{
    if (aGroupIndex < self->FaceExtraGroupsA_iSize)
    {
        DataItem* item = (DataItem*)self->FaceExtraEntriesA_pBuffer[aGroupIndex];
        return item->value;
    }

    return 0;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraCount

// @f4 0x140cb00d0  game/misc/ChargenUtils.cpp:1529
namespace ns_BGSChargenUtils_GetFaceExtraIntensity {
struct TESNPC;
struct Object;
struct Race;
struct TintEntries;

struct BGSCharacterTint_Entry
{
    uint64_t unk00;
    uint64_t pTemplate;
    uint16_t usIDLink;
    uint8_t cTintingValue;
};

struct Entry
{
    virtual float unk00();
    virtual float GetDefaultValue();
};

struct BGSCharacterTint_Template_Entry
{
    uint64_t unk00;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint32_t eSlot;
    uint16_t usUniqueID;
    uint8_t cFlags;
};

struct BSTArray_BGSCharacterTint_Template_Entry_ptr
{
    BGSCharacterTint_Template_Entry** pBuffer;
    uint64_t unk08;
    uint32_t iSize;
    uint32_t unk14;
};

struct BSTArray
{
    BSTArray_BGSCharacterTint_Template_Entry_ptr** pBuffer;
    uint64_t unk08;
    uint32_t iSize;
    uint32_t unk14;
};

struct Object
{
    uint64_t unk000, SourceFiles, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, pParentCell;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, data_pObjectReference, unk0e8, pLoadedData, pInventoryList;
    uint64_t spExtraList, unk108, unk110, pPostUpdateDispelList, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, pEditorLocForm, pEditorLocation;
    uint64_t pCurrentProcess, pActorMover, pSpeakingAnimArchType, spMovementController, pInitialPackage, pCombatController, pVendorFaction, AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340, unk348, AVStorage_ModifiersA_pBuffer, unk358, unk360, AVStorage_AVLock, pExclusiveBranch, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, pCastPowerItems, pSelectedPower, pRace, pPerks, spBiped, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8;
    uint64_t unk9c0, unk9c8, unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8;
    uint64_t unka00, unka08, unka10, unka18, unka20, unka28, unka30, unka38;
    uint64_t unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8;
    uint64_t unkac0, unkac8, unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8;
    uint64_t unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38;
    uint64_t unkb40, unkb48, unkb50, unkb58, unkb60, unkb68, unkb70, unkb78;
    uint64_t unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8;
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8;
    uint64_t unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38;
    uint64_t unkc40, unkc48, unkc50, unkc58, unkc60, unkc68, unkc70, unkc78;
    uint64_t unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0, unkcb8;
    uint64_t unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8, unkcf0, unkcf8;
    TintEntries* unkD00;
};

struct TESNPC
{
    uint64_t unk000, SourceFiles, unk010, unk018, unk020, unk028, unk030, ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040, unk048, unk050, PreviewTransform_pTransform, SoundTagComponent, unk068, unk070, unk078;
    uint64_t unk080, pDeathItem, pVoiceType, pBaseTemplateForm, ppTemplateFormA, pLegendChance, pLegendTemplate, FactionsA_pBuffer;
    uint64_t unk0c0, unk0c8, unk0d0, pContainerObjectsA, unk0e0, unk0e8, pSpellData, unk0f8;
    uint64_t unk100, unk108, AIPackList_listPackages_m_item, AIPackList_listPackages_m_pkNext, unk120, strFullName, unk130, unk138;
    uint64_t pData, unk148, pFormSkin, unk158, unk160, pKeywordsA, unk170, unk178;
    uint64_t spAttackDataMap, unk188, pPerksA, unk198, unk1a0, pProperties, unk1b0;
    Race* pFormRace;
    uint64_t unk1C0, pSpectatorOverRidePackList, pObserveCorpseOverRidePackList, pGuardWarnOverRidePackList, pEnterCombatOverRidePackList, pFollowerCommandPackList, pElevatorOverRidePackList, unk1F8;
    uint64_t pForcedType, unk208, pTerminal, unk218, unk220, AttachParents_pArray, unk230, data;
    uint64_t pCl, pHeadRelatedData, pGiftFilter, pCombatStyle, unk260, pOriginalRace, pFaceNPC, unk278;
    uint64_t unk280, unk288, unk290, ShortName, pFarSkin, pPowerArmorFurn, pDefOutfit, pSleepOutfit;
    uint64_t pDefaultPackList, pCrimeFaction, pHeadPartsA, pMorphRegionSliderValuesA, pFacialBoneRegionSliderValues, unk2e8, pRelationshipA, pMorphSliderValues;
    TintEntries* pTintingData;
};

struct BGSChargenUtils
{
    uint64_t mLock, pSinksA_pBuffer, unk010, unk018, pPendingRegistersA_pBuffer, unk028, unk030, pPendingUnregistersA_pBuffer;
    uint64_t unk040, unk048, unk050, rTargetActor;
    TESNPC* pTargetNPC;
    uint64_t pCacheNPC, pCharacterPresetsA, HairColorsA_pBuffer, unk080, unk088, pComplexionsA, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198, FacialBoneRegionAxisRemapping_pTerminator;
    uint64_t unk1a8, FacialBoneRegionAxisRemapping_pTable, unk1b8, unk1c0, unk1c8, TextureValueToFacialBoneRegionMap_pTerminator, unk1d8, TextureValueToFacialBoneRegionMap_pTable;
    uint64_t unk1e8, unk1f0, unk1f8, SliderAxisMapping_pTerminator, unk208, SliderAxisMapping_pTable, unk218, unk220;
    uint64_t unk228, RegionIDToMorphGroupMap_pTerminator, unk238, RegionIDToMorphGroupMap_pTable, unk248, unk250, unk258, RegionIDToTintGroupMap_pTerminator;
    uint64_t unk268, RegionIDToTintGroupMap_pTable, unk278, unk280, unk288, HeadPartTypeToRegionIDMap_pTerminator, unk298, HeadPartTypeToRegionIDMap_pTable;
    uint64_t unk2a8, unk2b0, unk2b8, RegionIDToEventTypeMap_pTerminator, unk2c8, RegionIDToEventTypeMap_pTable, MorphGroupsA_pBuffer, unk2e0;
    uint64_t unk2e8, unk2f0, unk2f8, unk300, MorphPresets_pTerminator, unk310, MorphPresets_pTable, FacePartCustomizationGroupsA_pBuffer;
    uint64_t unk328, unk330, FacePartCustomizationGroupEntriesA_pBuffer, unk340, unk348, pSkinToneCustomizationPalette, FaceExtraGroupsA_pBuffer, unk360;
    uint64_t unk368;
    BSTArray FaceExtraEntriesA;
    uint32_t uiTempFaceExtra;
    float GetFaceExtraIntensity(uint32_t groupIndex, uint32_t entryIndex, bool includeTemp);
};

extern Object* pPlayer;

TESNPC* Actor_GetNPC(Object* actor);
BGSCharacterTint_Entry* BGSCharacterTint_Entries_GetEntryByID(TintEntries* entries, uint16_t id);
Entry* TESRace_GetTintingTemplateEntryByID(Race* race, uint16_t id);

// src: PC_PDB_2019 0x140cb00d0
float BGSChargenUtils::GetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, bool abIncludeTempDetail)
{
    float fret = 0.0f;

    if (aGroupIndex < FaceExtraEntriesA.iSize &&
        (abIncludeTempDetail || aEntryIndex != uiTempFaceExtra))
    {
        BSTArray_BGSCharacterTint_Template_Entry_ptr* group = FaceExtraEntriesA.pBuffer[aGroupIndex];
        if (group != 0 && aEntryIndex < group->iSize)
        {
            BGSCharacterTint_Template_Entry* entry = group->pBuffer[aEntryIndex];
            if (entry != 0)
            {
                TintEntries* pentries;
                {
                    TESNPC* target = pTargetNPC;
                    if (Actor_GetNPC(pPlayer) == target)
                        pentries = pPlayer->unkD00;
                    else
                        pentries = target->pTintingData;
                }

                BGSCharacterTint_Entry* tintEntry = 0;
                if (pentries != 0)
                    tintEntry = BGSCharacterTint_Entries_GetEntryByID(pentries, entry->usUniqueID);

                if (tintEntry != 0)
                {
                    if ((entry->cFlags & 1) > 0)
                        fret = -1.0f;
                    else
                        fret = (float)tintEntry->cTintingValue * 0.01f;
                }
                else
                {
                    Race* prace = pTargetNPC->pFormRace;
                    if (prace != 0)
                    {
                        Entry* raceEntry = TESRace_GetTintingTemplateEntryByID(prace, entry->usUniqueID);
                        if (raceEntry != 0)
                            fret = raceEntry->GetDefaultValue();
                    }
                }
            }
        }
    }

    return fret;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraIntensity

// @f4 0x140cb0440  game/misc/ChargenUtils.cpp:1632
namespace ns_BGSChargenUtils_GetFaceExtraColorCount {
struct Entry
{
    char pad[0x18];
    uint32_t kind;     // 0x18
    char pad1c[0x24];
    uint32_t value;    // 0x40
};

struct BSTArray_BGSCharacterTint_Template_Entry_ptr
{
    Entry* Get(uint32_t i) const { if (i < iSize) { Entry** d = pBuffer; return d[i]; } return 0; }
    Entry** pBuffer;   // 0x00
    char pad08[8];
    uint32_t iSize;              // 0x10
};

struct Entry;
struct BGSChargenUtils
{
    char pad[0x370];
    BSTArray_BGSCharacterTint_Template_Entry_ptr** FaceExtraEntriesA_pBuffer;        // 0x370
    char pad378[8];
    uint32_t FaceExtraEntriesA_iSize;           // 0x380
    uint32_t GetFaceExtraColorCount(uint32_t row, uint32_t column);
};

uint32_t BGSChargenUtils::GetFaceExtraColorCount(uint32_t aGroupIndex, uint32_t aEntryIndex)
{
    uint32_t result = 0;
    if (aGroupIndex < FaceExtraEntriesA_iSize)
    {
        BSTArray_BGSCharacterTint_Template_Entry_ptr* r = FaceExtraEntriesA_pBuffer[aGroupIndex];
        if (r)
        {
            Entry* e = r->Get(aEntryIndex);
            if (e)
            {
                uint32_t kind = e->kind;
                if (kind - 7 <= 6 || kind == 0xf)
                    result = e->value;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraColorCount

// @f4 0x140cb0490  game/misc/ChargenUtils.cpp:1655
namespace ns_BGSChargenUtils_GetFaceExtraName {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

// An entry whose localised name sits at 0x08.
struct Entry
{
    void*                                  unk00;
    detail::BSFixedString<char, true>*     unused;
};

// An array: data, then a 32-bit count at 0x10.
template <class T> struct Array
{
    T*       pBuffer;  // 0x00
    void*    unk08;
    uint32_t iSize; // 0x10
};

struct BGSChargenUtils
{
    const char* BGSChargenUtils_GetFaceExtraName(uint32_t group, uint32_t index) const;

    uint8_t                              unk000[0x370];
    Array<char*>**             FaceExtraEntriesA_pBuffer;     // 0x370
    void*                                unk378;
    uint32_t                             FaceExtraEntriesA_iSize; // 0x380
};

// The localised text of entry [group][index], or null.
const char* BGSChargenUtils::BGSChargenUtils_GetFaceExtraName(uint32_t aGroupIndex, uint32_t aEntryIndex) const
{
    if (aGroupIndex < FaceExtraEntriesA_iSize)
    {
        Array<char*>* entries = FaceExtraEntriesA_pBuffer[aGroupIndex];
        if (entries && aEntryIndex < entries->iSize)
        {
            char* entry = entries->pBuffer[aEntryIndex];
            if (entry)
            {
                return GetTextAfterLocalizationId(*(const detail::BSFixedString<char, true>*)(entry + 8));
            }
        }
    }
    return NULL;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraName

// @f4 0x140cb04e0  game/misc/ChargenUtils.cpp:1674
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSChargenUtils_GetFaceExtraColorIndex {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

class BGSColorForm;

namespace BGSCharacterTint
{
// A tint the actor has applied.  src: PC_PDB_2019 (class names); the color's offset is reasoned from the reads here
class Entry
{
public:
    virtual ~Entry();

    char pad08[0x10];
    unsigned int uiColor;  // 0x18
};

class Entries
{
public:
    Entry* GetEntryByID(unsigned short ausID) const;
};

namespace Template
{
enum ENTRY_TYPE
{
    ENTRY_TYPE_PALETTE_FIRST = 7,
    ENTRY_TYPE_PALETTE_LAST = 13,
    ENTRY_TYPE_PALETTE_SKIN = 15
};

class Entry
{
public:
    virtual ~Entry();
    virtual float GetDefaultValue() const;

    char pad08[0x10];
    unsigned int eSlot;   // 0x18
    unsigned short usUniqueID;  // 0x1C
};

class Palette : public Entry
{
public:
    // One color choice of the palette.  src: PC_PDB_2019 (struct name, 24 bytes); only the color form is read here
    struct ColorValue
    {
        const BGSColorForm* pColorForm;
        char pad08[0x10];
    };

    unsigned int GetDefaultColor() const;
    unsigned short GetDefaultSwatchID() const;
    unsigned int GetTintingSwatchIndex(unsigned short ausSwatchID) const;

    char pad20[0x10];
    BSTArray<ColorValue, BSTArrayHeapAllocator> ColorValuesA;  // 0x30
};
}
}

// src: PC_PDB_2019 (class name); only the color read here is declared
class BGSColorForm
{
public:
    unsigned int GetColor() const { return (iFlags & 2) ? 0 : uiColor; }

    char pad00[0x30];
    unsigned int uiColor;  // 0x30
    char pad34[0xC];
    unsigned int iFlags;   // 0x40
};

class TESNPC
{
public:
    char pad000[0x300];
    BGSCharacterTint::Entries* pTintingData;  // 0x300
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    char pad000[0xD00];
    BGSCharacterTint::Entries* pTintingEntries;  // 0xD00
};

extern PlayerCharacter* pPlayer;

class BGSChargenUtils
{
public:
    unsigned int GetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex) const;

    char pad000[0x58];
    Actor& rTargetActor;                                                                                     // 0x58
    TESNPC* pTargetNPC;                                                                                      // 0x60
    char pad068[0x370 - 0x68];
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator> FaceExtraEntriesA;  // 0x370
};

// src: PC_PDB_2019 0x140cb04e0
unsigned int BGSChargenUtils::GetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex) const
{
    using namespace BGSCharacterTint::Template;
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    if (aGroupIndex < FaceExtraEntriesA.GetSize())
    {
        const BSTArray<const Entry*, BSTArrayHeapAllocator>* pEntries = FaceExtraEntriesA[aGroupIndex];
        if (pEntries && aEntryIndex < pEntries->GetSize())
        {
            const Entry* ptemplate = (*pEntries)[aEntryIndex];
            if (ptemplate && ((ptemplate->eSlot >= ENTRY_TYPE_PALETTE_FIRST && ptemplate->eSlot <= ENTRY_TYPE_PALETTE_LAST) ||
                           ptemplate->eSlot == ENTRY_TYPE_PALETTE_SKIN))
            {
                const Palette* pPalette = static_cast<const Palette*>(ptemplate);
                unsigned int uiColor;
                if (pPlayer->GetNPC() == pTargetNPC)
                {
                    const BGSCharacterTint::Entries* pPlayerTints = pPlayer->pTintingEntries;
                    const BGSCharacterTint::Entry* pTint = pPlayerTints->GetEntryByID(pPalette->usUniqueID);
                    if (pTint)
                        uiColor = pTint->uiColor;
                    else if (pPalette->GetDefaultValue() > 0.0f)
                        uiColor = pPalette->GetDefaultColor();
                    else
                        uiColor = static_cast<unsigned int>(-1);
                }
                else
                {
                    const BGSCharacterTint::Entry* pTint =
                        pTargetNPC->pTintingData ? pTargetNPC->pTintingData->GetEntryByID(pPalette->usUniqueID) : 0;
                    uiColor = pTint ? pTint->uiColor : static_cast<unsigned int>(-1);
                }
                for (unsigned int i = 0; uiIndex == static_cast<unsigned int>(-1) && i < pPalette->ColorValuesA.GetSize(); ++i)
                {
                    if (uiColor == pPalette->ColorValuesA[i].pColorForm->GetColor())
                        uiIndex = i;
                }
                if (uiIndex == static_cast<unsigned int>(-1))
                    uiIndex = pPalette->GetTintingSwatchIndex(pPalette->GetDefaultSwatchID());
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_BGSChargenUtils_GetFaceExtraColorIndex
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140cb0640  game/misc/ChargenUtils.cpp:1730
namespace ns_BGSChargenUtils_SetFaceExtraColorIndex {
struct SubItem {
    unsigned char unk0[0x30];
    unsigned int unk30;
    unsigned char unk34[0xc];
    unsigned char flags;
};

struct Entry {
    SubItem* item;
    float f;
    unsigned int unkC;
    unsigned char unk10[0x8];
};

struct Node {
    unsigned char unk0[0x18];
    unsigned int eSlot;
    unsigned short usUniqueID;
    unsigned char unk1e[0x12];
    Entry* entries;
};

struct BSTArray_BGSCharacterTint_Template_Entry_ptr {
    Node** pBuffer;
    unsigned char unk8[8];
    unsigned int iSize;
};

struct GlobalMgr {
    unsigned char unk0[0x3228];
    BSSpinLock lock;
};

struct BGSChargenUtils {
    unsigned char unk0[0x60];
    void* pTargetNPC;
    unsigned char unk68[0x308];
    BSTArray_BGSCharacterTint_Template_Entry_ptr** FaceExtraEntriesA_pBuffer;
    unsigned char unk378[8];
    unsigned int FaceExtraEntriesA_iSize;
    unsigned char unk384[0x190];
    unsigned char bNeedsCustomizationUpdate;

    void Apply(unsigned int bIdx, unsigned int nIdx, unsigned int eIdx);
};

extern GlobalMgr* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern void TESNPC_SetTintingData(void* a, unsigned short b, float c, unsigned int d);
extern void* Actor_GetNPC(void* mgr);
extern void PlayerCharacter_SetTintingData(void* mgr, unsigned short b, float c, unsigned int d);

void BGSChargenUtils::Apply(unsigned int aGroupIndex, unsigned int aEntryIndex, unsigned int aColorIndex) {
    if (aGroupIndex < FaceExtraEntriesA_iSize) {
        BSTArray_BGSCharacterTint_Template_Entry_ptr* b = FaceExtraEntriesA_pBuffer[aGroupIndex];
        if (b && aEntryIndex < b->iSize) {
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->lock.Lock();
            Node* n = b->pBuffer[aEntryIndex];
            if (n && ((unsigned int)(n->eSlot - 7) <= 6 || n->eSlot == 0xf)) {
                Entry* e = &n->entries[aColorIndex];
                SubItem* it = e->item;
                float intensity = e->f;
                unsigned int val = (it->flags & 2) ? 0 : it->unk30;
                TESNPC_SetTintingData(pTargetNPC, n->usUniqueID, intensity, val);
                if (Actor_GetNPC(pPlayer) == pTargetNPC) {
                    SubItem* it2 = n->entries[aColorIndex].item;
                    unsigned int val2 = (it2->flags & 2) ? 0 : it2->unk30;
                    PlayerCharacter_SetTintingData(pPlayer, n->usUniqueID, intensity, val2);
                }
                bNeedsCustomizationUpdate = 1;
            }
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->lock.Unlock();
        }
    }
}
}   // namespace ns_BGSChargenUtils_SetFaceExtraColorIndex

// @f4 0x140cb07a0  game/misc/ChargenUtils.cpp:1438
namespace ns_BGSChargenUtils_ClearFaceExtras {
// addr: 0x140cb07a0
// src: PC_PDB_2019 0x140cb07a0
// src: reasoned, layout from PC_PDB_2019 0x140cb07a0
template <class T> class LocalBSTArray {
public:
  class iterator {
  public:
    T* p;
    iterator(T* a) : p(a) {}
    T& operator*() const { return *p; }
    iterator& operator++() { ++p; return *this; }
    bool operator!=(const iterator& o) const { return p != o.p; }
  };
  T* data; unsigned long long cap; unsigned int size;
  iterator begin() { return iterator(size == 0 ? 0 : data); }
  iterator end() { return iterator(size == 0 ? 0 : data + size); }
};
class Entry { public: char pad[0x1c]; unsigned short id; };
class TESNPC {
public:
  virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
  virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
  virtual void AddChange(unsigned int a);
  void TESNPC_SetTintingData(unsigned short a, float b, unsigned int c);
};
class Actor { public: TESNPC* Actor_GetNPC() const; };
class PlayerCharacter : public Actor { public: void PlayerCharacter_SetTintingData(unsigned short a, float b, unsigned int c); };
extern PlayerCharacter* pPlayer;
class BGSChargenUtils {
public:
  char pad0[0x60];
  TESNPC* pTargetNPC;
  char pad1[0x370 - 0x68];
  LocalBSTArray<LocalBSTArray<Entry*>*> FaceExtraEntriesA;
  char pad2[0x514 - 0x388];
  bool bNeedsCustomizationUpdate;
  void BGSChargenUtils_ClearFaceExtras();
};
void BGSChargenUtils::BGSChargenUtils_ClearFaceExtras() {
  for (LocalBSTArray<Entry*>* a : FaceExtraEntriesA) {
    for (Entry* ptemplate : *a) {
      pTargetNPC->TESNPC_SetTintingData(ptemplate->id, 0.0f, 0xffffffff);
      if (pPlayer->Actor_GetNPC() == pTargetNPC)
        pPlayer->PlayerCharacter_SetTintingData(ptemplate->id, 0.0f, 0xffffffff);
    }
  }
  pTargetNPC->AddChange(0x800);
  bNeedsCustomizationUpdate = true;
}
}   // namespace ns_BGSChargenUtils_ClearFaceExtras

// @f4 0x140cb08b0  game/misc/ChargenUtils.cpp:1457
namespace ns_BGSChargenUtils_RemoveTemporaryFaceExtra {
struct BGSChargenUtils;
struct Object2;
struct BGSCharacterTint_Template_Entry;
struct TESNPC;

struct BGSChargenUtils
{
    uint8_t pad0[0x60];
    TESNPC* pTargetNPC; // +0x60
    uint8_t pad68[0x308];
    void* FaceExtraEntriesA_pBuffer; // +0x370
    uint8_t pad378[0x8];
    unsigned int FaceExtraEntriesA_iSize; // +0x380
    uint8_t pad384[0x4];
    unsigned int uiTempFaceExtra; // +0x388
    uint8_t pad38c[0x188];
    unsigned char bNeedsCustomizationUpdate; // +0x514
    void RemoveTemporaryFaceExtra(unsigned int apArg2);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
};

struct BGSCharacterTint_Template_Entry
{
    uint8_t pad0[0x1c];
    unsigned short usUniqueID; // +0x1c
};

struct TESNPC
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int);
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void TESNPC_SetTintingData(void*, int, float, int);
void* Actor_GetNPC(void*);
void PlayerCharacter_SetTintingData(void*, int, float, int);

void BGSChargenUtils::RemoveTemporaryFaceExtra(unsigned int aCurrentGroupIndex)
{
    if ((unsigned int)aCurrentGroupIndex < FaceExtraEntriesA_iSize && (((void**)FaceExtraEntriesA_pBuffer)[(unsigned int)aCurrentGroupIndex]) != 0)
    {
        Object2* sub = (Object2*)(((void**)FaceExtraEntriesA_pBuffer)[(unsigned int)aCurrentGroupIndex]);
        if (uiTempFaceExtra < sub->m10)
        {
            BGSCharacterTint_Template_Entry* ptempTemplate = (BGSCharacterTint_Template_Entry*)(((void**)sub->m0)[(unsigned int)uiTempFaceExtra]);
            TESNPC_SetTintingData(pTargetNPC, ptempTemplate->usUniqueID, 0.0f, -1);
            if (Actor_GetNPC(pPlayer) == pTargetNPC)
            {
                PlayerCharacter_SetTintingData(pPlayer, ptempTemplate->usUniqueID, 0.0f, -1);
            }
            pTargetNPC->AddChange(0x800);
            bNeedsCustomizationUpdate = 1;
            uiTempFaceExtra = 0xffffffff;
            return;
        }
        uiTempFaceExtra = 0xffffffff;
        return;
    }
    uiTempFaceExtra = 0xffffffff;
}
}   // namespace ns_BGSChargenUtils_RemoveTemporaryFaceExtra

// @f4 0x140cb0980  game/misc/ChargenUtils.cpp:1477
namespace ns_BGSChargenUtils_GetHasFaceExtrasApplied {
// BGSChargenUtils::GetHasFaceExtrasApplied: whether any face-extra tint of the target NPC is applied with a value
// above zero.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            unsigned short QID() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1c); }
        };
    }

    class Entry
    {
    public:
        unsigned char QValue() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x12); }
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;
    };
}

class TESNPC
{
public:
    BGSCharacterTint::Entries* QTintEntries() const { return *reinterpret_cast<BGSCharacterTint::Entries* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};


typedef BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> TintTemplateArray;

class BGSChargenUtils
{
public:
    bool GetHasFaceExtrasApplied() const;

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>& QFaceExtraEntries() const { return *reinterpret_cast<const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>*>(this + 0x370); }
};

// src: PC_PDB_2019 0x140cb0980
bool BGSChargenUtils::GetHasFaceExtrasApplied() const
{
    BGSCharacterTint::Entries* pdata = QTargetNPC()->QTintEntries();
    if (pdata)
    {
        typedef BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>::const_iterator GroupIt;
        GroupIt itGroup = QFaceExtraEntries().begin();
        GroupIt itGroupEnd = QFaceExtraEntries().end();
        if (itGroup != itGroupEnd)
        {
            for (; itGroup != itGroupEnd; ++itGroup)
            {
                const TintTemplateArray& rEntries = **itGroup;
                for (TintTemplateArray::const_iterator it = rEntries.begin(), itEnd = rEntries.end(); it != itEnd; ++it)
                {
                    BGSCharacterTint::Entry* pEntry = pdata->GetEntryByID((*it)->QID());
                    if (pEntry && pEntry->QValue() * 0.01f > 0.0f)
                        return true;
                }
            }
            return false;
        }
        return false;
    }
    return false;
}
}   // namespace ns_BGSChargenUtils_GetHasFaceExtrasApplied

// @f4 0x140cb0ac0  game/misc/ChargenUtils.cpp:2403
namespace ns_BGSChargenUtils_DoUpdate {
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {};
template <class R, class H> class BSPointerHandle {
public:
  unsigned iBits;
  BSPointerHandle(const BSPointerHandle &h) : iBits(h.iBits) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR {
public:
  struct Methods {
    void *referenceFunctions[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  } *methods;
  RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x2f8];
  AIProcess *currentProcess;
  char stateBeforeFlags[0x138];
  unsigned moreFlags;
  bool CanScaleFaceBones() const { return ((moreFlags >> 5) & 1) != 0; }
};
class TESNPC;
class BSFaceGenManager {
public:
  void QueueCustomizationTexturesForNPC(TESNPC *, NiAVObject *, bool, bool, void (*)(void *),
                     void (*)(void *), void *, void **);
};
extern BSFaceGenManager *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern void Actor_Reset3D(Actor *, bool, unsigned, bool, unsigned);
extern void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(const BSFixedString &, float &);
extern void TESNPC_ScaleFaceBones_NiAVObject(const TESNPC *, NiAVObject *, bool);
extern BSFaceGenNiNode *AIProcess_GetFaceSkinnedNode(AIProcess *);
extern bool AIProcess_QFaceGenLoadPending(const AIProcess *);

struct MorphTable {
  struct Entry {
    const BSFixedString &key;
    float value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSChargenUtils;
struct ApplyMorph {
  BSFaceGenNiNode *&phead;
  BGSChargenUtils *__this;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_ff875f0b(MorphTable *, const ApplyMorph &);
class BGSChargenUtils {
public:
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char appearance[0x4e0 - 0x68];
  struct {
    void *allocator;
    MorphTable table;
  } MorphSliderDeltas;
  unsigned uiLastCharacterPreset;
  bool bNeedsCustomizationUpdate, bNeedsFaceUpdate, bNeedsBodyUpdate,
      bNeedsMorphUpdate, bNeedsFullUpdate;
  char textureHandles[0x540 - 0x519];
  void *spCustomizationData;
  void DoUpdate();
};
// src: PC_PDB_2019 0x140cb0ac0
void BGSChargenUtils::DoUpdate() {
  if (bNeedsFaceUpdate && bNeedsBodyUpdate)
    bNeedsFullUpdate = true;
  if (bNeedsFullUpdate) {
    Actor_Reset3D(&rTargetActor, false, 0, true, 0);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsFaceUpdate) {
    if (rTargetActor.CanScaleFaceBones()) {
      NiAVObject *root = rTargetActor.methods->Get3D(&rTargetActor);
      TESNPC_ScaleFaceBones_NiAVObject(pTargetNPC, root, false);
    } else {
      Actor_Reset3D(&rTargetActor, false, 0, true, 0);
      {
        MorphTable &table = MorphSliderDeltas.table;
        MorphTable::Entry *entry = table.entries;
        if (entry) {
          unsigned left = table.capacity;
          while (left--) {
            if (entry->next) {
              BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(entry->key, entry->value);
              entry->next = 0;
            }
            ++entry;
          }
        } else
          table.capacity = 0;
        table.lastFree = table.freeCount = table.capacity;
      }
      bNeedsCustomizationUpdate = false;
    }
    bNeedsMorphUpdate = false;
  } else if (bNeedsBodyUpdate) {
    Actor_Reset3D(&rTargetActor, false, 0, true, 12);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsMorphUpdate) {
    Actor &actor = rTargetActor;
    AIProcess *process = actor.currentProcess;
    BSFaceGenNiNode *phead = AIProcess_GetFaceSkinnedNode(process);
    ApplyMorph apply = {phead, this};
    BSTScatterTableBase_ForEachImpl_lambda_ff875f0b(&MorphSliderDeltas.table, apply);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsMorphUpdate = false;
  }
  if (bNeedsCustomizationUpdate &&
      (!rTargetActor.currentProcess ||
       !AIProcess_QFaceGenLoadPending(rTargetActor.currentProcess))) {
    RefHandle href = rTargetActor.GetHandle();
    BSFaceGenManager *manager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
    manager->QueueCustomizationTexturesForNPC(
        pTargetNPC, rTargetActor.methods->Get3D(&rTargetActor), true, false,
        AIProcess::SetFaceGenLoadPending, AIProcess::ClearFaceGenLoadPending,
        reinterpret_cast<void *>(size_t(href.iBits)), &spCustomizationData);
    bNeedsCustomizationUpdate = false;
  }
  bNeedsFullUpdate = false;
  bNeedsFaceUpdate = false;
  bNeedsBodyUpdate = false;
}
}   // namespace ns_BGSChargenUtils_DoUpdate

// @f4 0x140cb0e20  game/misc/ChargenUtils.cpp:2482
uint64_t Actor_Reset3D(Actor*, uint32_t, uint32_t, uint8_t, uint32_t);

uint64_t BGSChargenUtils_ForceFullUpdate(layout::BGSChargenUtils* self)
{
    Actor* value1 = self->rTargetActor;
    const uint64_t callResult1 = Actor_Reset3D(value1, 0, 0, 1, 0);
    return callResult1;
}

// @f4 0x140cb0e80  game/misc/ChargenUtils.cpp:1763
namespace ns_BGSChargenUtils_CreateUndoPoint {
class BGSChargenUtils;
void BGSChargenUtils_CreatePoint(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_CreatePoint).
void BGSChargenUtils_CreateUndoPoint(void* self, uint32_t aeType, uint32_t auiTargetRegion)
{
    BGSChargenUtils_CreatePoint(self, (static_cast<char*>(self) + 0x390), aeType, auiTargetRegion);
}
}   // namespace ns_BGSChargenUtils_CreateUndoPoint

// @f4 0x140cb0ea0  game/misc/ChargenUtils.cpp:1769
namespace ns_BGSChargenUtils_Undo {
class BGSChargenUtils;
void BGSChargenUtils_RestorePoint(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_RestorePoint).
void BGSChargenUtils_Undo(void* self)
{
    BGSChargenUtils_RestorePoint(self, (static_cast<char*>(self) + 0x390));
}
}   // namespace ns_BGSChargenUtils_Undo

// @f4 0x140cb0ec0  game/misc/ChargenUtils.cpp:1775
// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void BGSChargenUtils_ClearSaveData(layout::BGSChargenUtils* self)
{
    self->kSaveData.eType = 0x8;
    *reinterpret_cast<uint32_t*>((reinterpret_cast<char*>(self) + 0x40C)) = 0xFFFFFFFF;
    self->kSaveData.uiTargetID = 0xFFFFFFFF;
    self->kSaveData.fFeatureModifier = 0.0f;
}

// @f4 0x140cb0ef0  game/misc/ChargenUtils.cpp:1782
namespace ns_BGSChargenUtils_CreateSavePoint {
class BGSChargenUtils;
void BGSChargenUtils_CreatePoint(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_CreatePoint).
void BGSChargenUtils_CreateSavePoint(void* self, uint32_t aeType, uint32_t auiTargetRegion)
{
    BGSChargenUtils_CreatePoint(self, (static_cast<char*>(self) + 0x400), aeType, auiTargetRegion);
}
}   // namespace ns_BGSChargenUtils_CreateSavePoint

// @f4 0x140cb0f10  game/misc/ChargenUtils.cpp:1788
namespace ns_BGSChargenUtils_Load {
class BGSChargenUtils;
void BGSChargenUtils_RestorePoint(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_RestorePoint).
void BGSChargenUtils_Load(void* self)
{
    BGSChargenUtils_RestorePoint(self, (static_cast<char*>(self) + 0x400));
}
}   // namespace ns_BGSChargenUtils_Load

// @f4 0x140cb0f30  game/misc/ChargenUtils.cpp:1880
namespace ns_BGSChargenUtils_RevertCharacter {
extern bool CopyNPCFaceDataToActor(void*, void*);

// src: REASONED dispatches the two referenced objects before setting the observed flag.
void DispatchAndSetFlagAt518(layout::BGSChargenUtils* context) {
    CopyNPCFaceDataToActor(context->rTargetActor,
                  context->pCacheNPC);
    context->bNeedsFullUpdate = true;
}
}   // namespace ns_BGSChargenUtils_RevertCharacter

// @f4 0x140cb11a0  game/misc/ChargenUtils.cpp:1803
namespace ns_BGSChargenUtils_CreatePoint {
extern NiPoint3 NiPoint3_ZERO;
struct BGSCharacterMorph_Transform {
  NiPoint3 kPosition, kRotation, kScale;
  BGSCharacterMorph_Transform() {
    kPosition = NiPoint3_ZERO;
    kRotation = NiPoint3_ZERO;
    kScale = NiPoint3_ZERO;
  }
};
class Actor;
class TESNPC {
public:
  char appearance[0x278];
  struct {
    float thin, muscular, large;
  } MorphWeight;
  char customization[0x300 - 0x284];
  void *pTintingData;
};
class BGSChargenUtils {
public:
  enum UndoType { UNDO_WEIGHT, UNDO_SCULPT, UNDO_HAIRCOLOR, UNDO_HAIRSTYLE, UNDO_BEARD, UNDO_DETAILS, UNDO_COLOR, UNDO_MORPHS };
  struct UndoData {
    struct Vec3 {
      float x, y, z;
    };
    struct Transform {
      Vec3 Pos, Rot;
      float Scale;
    };
    UndoType eType;
    unsigned uiTargetID;
    float fFeatureModifier;
    union {
      unsigned uiFeatureIndex;
      Vec3 kWeight;
      Transform kTransform;
    };
    struct {
      void *entries;
      unsigned capacity;
      unsigned allocatorState;
      unsigned count;
    } kTintEntries;
    char MorphSliderValues[48];
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;

private:
  void CreatePoint(UndoData &, UndoType, unsigned);
};
struct PlayerCharacter {
  char playerState[0xd00];
  void *tintEntries;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer;
extern void BGSCharacterTint_Entries_CopyFrom(void *, void *);
extern void BGSCharacterTint_Entries_Clear(void *);
extern void TESNPC_GetFacialBoneRegionTransform(TESNPC const *self, unsigned int auiRegionID, void *arTransform);
extern unsigned int BGSChargenUtils_GetHairColorIndex(BGSChargenUtils const *self);
extern unsigned int BGSChargenUtils_GetHeadPartIndex(BGSChargenUtils const *self, int aeType);
extern unsigned int BGSChargenUtils_GetFacialRegionFromHeadPartType(BGSChargenUtils const *self, int aeType);
extern unsigned int BGSChargenUtils_GetSkinToneColorIndex(BGSChargenUtils const *self);
extern void TESNPC_CopyMorphSlidersTo(TESNPC const *self, void *arCopyTo);
// src: PC_PDB_2019 0x140cb11a0
void BGSChargenUtils::CreatePoint(UndoData &arData, UndoType aeType, unsigned auiTargetRegion) {
  arData.uiFeatureIndex = ~0u;
  arData.fFeatureModifier = 0;
  arData.eType = aeType;
  arData.uiTargetID = auiTargetRegion;
  switch (aeType) {
  case UNDO_WEIGHT: {
    const TESNPC *npc = pTargetNPC;
    arData.kWeight.x = npc->MorphWeight.thin;
    arData.kWeight.y = npc->MorphWeight.muscular;
    arData.kWeight.z = npc->MorphWeight.large;
    break;
  }
  case UNDO_SCULPT: {
    BGSCharacterMorph_Transform ktransform;
    TESNPC_GetFacialBoneRegionTransform(pTargetNPC, auiTargetRegion, &ktransform);
    arData.uiTargetID = auiTargetRegion;
    arData.kTransform.Pos.x = ktransform.kPosition.x;
    arData.kTransform.Pos.y = ktransform.kPosition.y;
    arData.kTransform.Pos.z = ktransform.kPosition.z;
    arData.kTransform.Rot.x = ktransform.kRotation.x;
    arData.kTransform.Rot.y = ktransform.kRotation.y;
    arData.kTransform.Rot.z = ktransform.kRotation.z;
    arData.kTransform.Scale = ktransform.kScale.x;
    TESNPC_CopyMorphSlidersTo(pTargetNPC, arData.MorphSliderValues);
    break;
  }
  case UNDO_HAIRCOLOR:
    arData.uiFeatureIndex = BGSChargenUtils_GetHairColorIndex(this);
    break;
  case UNDO_HAIRSTYLE:
    arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, BGSHeadPart::HeadPartHair);
    break;
  case UNDO_BEARD:
    arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, BGSHeadPart::HeadPartFacialHair);
    break;
  case UNDO_DETAILS: {
    void *ptintingData = &rTargetActor == TESObjectREFR_pPlayerRefr ? pPlayer->tintEntries : pTargetNPC->pTintingData;
    if (ptintingData)
      BGSCharacterTint_Entries_CopyFrom(&arData.kTintEntries, ptintingData);
    else
      BGSCharacterTint_Entries_Clear(&arData.kTintEntries);
    break;
  }
  case UNDO_COLOR: {
    const unsigned region = BGSChargenUtils_GetFacialRegionFromHeadPartType(this, BGSHeadPart::HeadPartEyes);
    if (arData.uiTargetID == region)
      arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, BGSHeadPart::HeadPartEyes);
    else
      arData.uiFeatureIndex = BGSChargenUtils_GetSkinToneColorIndex(this);
    break;
  }
  case UNDO_MORPHS:
    TESNPC_CopyMorphSlidersTo(pTargetNPC, arData.MorphSliderValues);
    break;
  }
}
}   // namespace ns_BGSChargenUtils_CreatePoint

// @f4 0x140cb1420  game/misc/ChargenUtils.cpp:1887
namespace ns_BGSChargenUtils_RestorePoint {

struct TESNPC {
    virtual void slot_00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void slot_05() = 0;
    virtual void slot_06() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void Notify(uint32_t flags) = 0;
};

struct Entry {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual int GetKind() = 0;
    uint64_t field_08;
    uint16_t index;
    uint8_t weight;
    uint8_t field_13;
    uint32_t field_14;
};

struct PaletteEntry : Entry {
    uint32_t color;
};

struct Entries {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    struct iterator {
        Entry** p;
        iterator(Entry** ptr) : p(ptr) {}
        Entry* operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data)); }
    iterator end() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data) + base.size); }
};

struct Manager {
    char pad[0x3228];
    BSSpinLock lock;
};

struct Transform {
    float values[9];
};

struct BSTDefaultScatterTable_unsigned_int_float {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    void* field_18;
    void* pTable;
};

struct Scratch {
    uint32_t field_00;
    uint32_t field_04;
    BSTDefaultScatterTable_unsigned_int_float inner;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* pPlayer;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern char BSTScatterTableKernel_deadbeef_uint_float;

void TESNPC_SetMorphWeight(TESNPC* record, NiPoint3* values);
void TESNPC_SetFacialBoneRegionTransform(TESNPC* record, uint32_t id, Transform* transform);
void TESNPC_CopyMorphSlidersTo(TESNPC* record, Scratch* scratch);
bool BSContainer_CompareMaps_unsigned_int_float_BSTDefaultScatterTable(Scratch* scratch, void* data);
void TESNPC_CopyMorphSlidersFrom(TESNPC* record, void* data);
void BSTScatterTableBase_dtor_uint_float(BSTDefaultScatterTable_unsigned_int_float* object);
void TESNPC_FreeTintingData(TESNPC* record, uint32_t arg);
void PlayerCharacter_FreeTintingData(void* player);
void TESNPC_SetTintingData(TESNPC* record, uint32_t index, float weight, uint32_t color);
void PlayerCharacter_SetTintingData(void* player, uint32_t index, float weight, uint32_t color);

class BGSChargenUtils {
public:
    enum UndoType {
        UNDO_WEIGHT = 0,
        UNDO_HAIRCOLOR = 2,
        UNDO_MORPHS = 7
    };

    struct UndoData {
        UndoType eType;
        uint32_t uiTargetID;
        float fFeatureModifier;
        union {
            NiPoint3 kWeight;
            float kTransform[7];
            uint32_t uiFeatureIndex;
        };
        Entries kTintEntries;
        char MorphSliderValues[0x30];
    };

    char pad_00[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char pad_68[0x514 - 0x68];
    uint8_t bNeedsCustomizationUpdate;
    uint8_t bNeedsFaceUpdate;
    uint8_t bNeedsBodyUpdate;
    uint8_t bNeedsMorphUpdate;
    uint8_t bNeedsFullUpdate;

    void RestorePoint(UndoData& arData);
};

void BGSChargenUtils_SetHairColor(BGSChargenUtils* handler, uint32_t value);
void BGSChargenUtils_SetHeadPart(BGSChargenUtils* handler, uint32_t kind, uint32_t value);
uint32_t BGSChargenUtils_GetFacialRegionFromHeadPartType(BGSChargenUtils* handler, uint32_t kind);
void BGSChargenUtils_SetSkinToneColorIndex(BGSChargenUtils* handler, uint32_t value);

void BGSChargenUtils::RestorePoint(BGSChargenUtils::UndoData& arData)
{
    switch (arData.eType) {
    case UNDO_WEIGHT: {
        NiPoint3 kweight;
        kweight.x = arData.kWeight.x;
        kweight.y = arData.kWeight.y;
        kweight.z = arData.kWeight.z;
        TESNPC_SetMorphWeight(pTargetNPC, &kweight);
        pTargetNPC->Notify(0x4000);
        bNeedsBodyUpdate = 1;
        break;
    }
    case ::BGSChargenUtils::UNDO_SCULPT: {
        Transform ktransform;
        ktransform.values[7] = NiPoint3_ZERO_y;
        ktransform.values[8] = NiPoint3_ZERO_z;
        ktransform.values[0] = arData.kTransform[0];
        ktransform.values[1] = arData.kTransform[1];
        ktransform.values[2] = arData.kTransform[2];
        ktransform.values[3] = arData.kTransform[3];
        ktransform.values[4] = arData.kTransform[4];
        ktransform.values[5] = arData.kTransform[5];
        ktransform.values[6] = arData.kTransform[6];
        TESNPC_SetFacialBoneRegionTransform(pTargetNPC, arData.uiTargetID, &ktransform);
        Scratch compareMap;
        compareMap.inner.uiSize = 0;
        compareMap.inner.uiFree = 0;
        compareMap.inner.uiLastFree = 0;
        compareMap.inner.pTable = 0;
        compareMap.inner.pTerminator = &BSTScatterTableKernel_deadbeef_uint_float;
        TESNPC_CopyMorphSlidersTo(pTargetNPC, &compareMap);
        if (!BSContainer_CompareMaps_unsigned_int_float_BSTDefaultScatterTable(&compareMap, arData.MorphSliderValues)) {
            TESNPC_CopyMorphSlidersFrom(pTargetNPC, arData.MorphSliderValues);
            bNeedsFullUpdate = 1;
        } else {
            bNeedsFaceUpdate = 1;
        }
        pTargetNPC->Notify(0x800);
        BSTScatterTableBase_dtor_uint_float(&compareMap.inner);
        break;
    }
    case UNDO_HAIRCOLOR:
        BGSChargenUtils_SetHairColor(this, arData.uiFeatureIndex);
        break;
    case ::BGSChargenUtils::UNDO_HAIRSTYLE:
        BGSChargenUtils_SetHeadPart(this, BGSHeadPart::HeadPartHair, arData.uiFeatureIndex);
        break;
    case ::BGSChargenUtils::UNDO_BEARD:
        BGSChargenUtils_SetHeadPart(this, BGSHeadPart::HeadPartFacialHair, arData.uiFeatureIndex);
        break;
    case ::BGSChargenUtils::UNDO_DETAILS: {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->lock.Lock();
        TESNPC_FreeTintingData(pTargetNPC, 0);
        if (&rTargetActor == TESObjectREFR_pPlayerRefr) {
            PlayerCharacter_FreeTintingData(pPlayer);
        }
        uint32_t uicolor = 0xFFFFFFFF;
        for (Entry* entry : arData.kTintEntries) {
            if (entry->GetKind() == 1) {
                uicolor = static_cast<PaletteEntry*>(entry)->color;
            }
            TESNPC_SetTintingData(pTargetNPC, entry->index, entry->weight * 0.01f, uicolor);
            if (&rTargetActor == TESObjectREFR_pPlayerRefr) {
                PlayerCharacter_SetTintingData(pPlayer, entry->index, entry->weight * 0.01f, uicolor);
            }
        }
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->lock.Unlock();
        pTargetNPC->Notify(0x800);
        bNeedsCustomizationUpdate = 1;
        break;
    }
    case ::BGSChargenUtils::UNDO_COLOR:
        if (arData.uiTargetID == BGSChargenUtils_GetFacialRegionFromHeadPartType(this, BGSHeadPart::HeadPartEyes)) {
            BGSChargenUtils_SetHeadPart(this, BGSHeadPart::HeadPartEyes, arData.uiFeatureIndex);
        } else {
            BGSChargenUtils_SetSkinToneColorIndex(this, arData.uiFeatureIndex);
        }
        break;
    case UNDO_MORPHS:
        TESNPC_CopyMorphSlidersFrom(pTargetNPC, arData.MorphSliderValues);
        bNeedsFullUpdate = 1;
        break;
    }
}
}   // namespace ns_BGSChargenUtils_RestorePoint

// @f4 0x140cb1840  game/ai/AIProcess.h:1380
namespace ns_ChargenUtils_lambda_4e3f47fa_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ChargenUtils_lambda_4e3f47fa_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_4e3f47fa_operator_call

// @f4 0x140cb1870  game/ai/AIProcess.h:1395
namespace ns_ChargenUtils_lambda_ee98ac1f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ChargenUtils_lambda_ee98ac1f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_ee98ac1f_operator_call

// @f4 0x140cb18b0  game/misc/ChargenUtils.cpp:171
namespace ns_CopyNPCFaceData {
void TESNPC_CopyMorphAndHeadDataFromNPC();
char* Actor_GetNPC(char*);
char* PlayerCharacter_FreeTintingData(char*, char*);
char* BGSCharacterTint_Entries_CopyFrom(char*, char*);
extern char* pPlayer;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
char* CopyNPCFaceData(char* arCopyTo)
{
    TESNPC_CopyMorphAndHeadDataFromNPC();
    char* value2 = pPlayer;
    char* result3 = Actor_GetNPC(value2);
    if (arCopyTo == result3) {
        char* value4 = *reinterpret_cast<char**>((arCopyTo + 0x300));
        char* value5 = pPlayer;
        if (value4 != 0) {
            char* value6 = *reinterpret_cast<char**>((value5 + 0xD00));
            return BGSCharacterTint_Entries_CopyFrom(value6, value4);
        }
        return PlayerCharacter_FreeTintingData(value5, value4);
    }
    return result3;
}
}   // namespace ns_CopyNPCFaceData

// @f4 0x140cb1910  game/misc/ChargenUtils.cpp:187
namespace ns_CopyNPCFaceDataToActor {
uint64_t Actor_GetNPC(uint64_t);
uint64_t TESNPC_CopyMorphAndHeadDataFromNPC(uint64_t, uint64_t);
class TESActorBase {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};
class DispatchInterface_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};
uint64_t PlayerCharacter_FreeTintingData(uint64_t, uint64_t);
uint64_t BGSCharacterTint_Entries_CopyFrom(uint64_t, uint64_t);

extern uint64_t pPlayer;

uint8_t CopyNPCFaceDataToActor(uint64_t arCopyTo, uint64_t apNPCToCopyFrom)
{
    const uint64_t callResult131 = Actor_GetNPC(arCopyTo);
    if (!(callResult131 == 0)) {
        if (!(apNPCToCopyFrom == 0)) {
            TESNPC_CopyMorphAndHeadDataFromNPC(callResult131, apNPCToCopyFrom);
            const uint64_t value421 = pPlayer;
            const uint64_t callResult491 = Actor_GetNPC(value421);
            if (!(callResult131 != callResult491)) {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(callResult131 + 0x300);
                const uint64_t value661 = pPlayer;
                if (!(value591 == 0)) {
                    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value661 + 0xd00);
                    BGSCharacterTint_Entries_CopyFrom(value781, value591);
                } else {
                    PlayerCharacter_FreeTintingData(value661, value591);
                }
            }
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<TESActorBase*>(callResult131)->AddChange(0x800);
            const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<DispatchInterface_7a*>(callResult131)->AddChange(0x4000);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_CopyNPCFaceDataToActor

// @f4 0x140cb19b0  game/misc/ChargenUtils.cpp:202
namespace ns_ForceFullUpdateHelper {
struct Object;
void Actor_Reset3D(Object* object, void* a, void* b, bool c, uint32_t d);

// Calls the worker with defaults.
void ForceFullUpdateHelper(Object* arActor)
{
    Actor_Reset3D(arActor, 0, 0, true, 0);
}
}   // namespace ns_ForceFullUpdateHelper

// @f4 0x140cb1a00  game/misc/ChargenUtils.cpp:1091
namespace ns_ChargenUtils_lambda_c78a9c10_operator_call {
// Facial bone region data used by the character generation face copy. // src: PDB 1.10.155
struct FacialBoneRegion
{
    void* pOwner;           // +0x00
    const void* pTransform; // +0x08
};

// Owner object holding the target actor. // src: PDB 1.10.155
struct RegionOwner
{
    char pad[0x60];
    void* pNpc;             // +0x60
};

// Source of the bone-region index. // src: PDB 1.10.155
struct RegionIndexSource
{
    char pad[0x88];
    int regionIndex;        // +0x88
};

// TESNPC::SetFacialBoneRegionTransform // src: PDB 1.10.155
void TESNPC_SetFacialBoneRegionTransform(void* pNpc, int regionIndex, const void* pTransform);

// ChargenUtils lambda operator() // src: PDB 1.10.155
__int64 ChargenUtils_lambda_c78a9c10_operator_call(const FacialBoneRegion* apRegion, const RegionIndexSource* a2)
{
    const RegionOwner* owner = (const RegionOwner*)apRegion->pOwner;
    TESNPC_SetFacialBoneRegionTransform(owner->pNpc, a2->regionIndex, apRegion->pTransform);
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_c78a9c10_operator_call

// @f4 0x140cb1a50  game/misc/ChargenUtils.cpp:1104
namespace ns_ChargenUtils_lambda_3a03efb2_operator_call {
struct BGSCharacterMorph_FacialBoneRegion;
struct Object;
struct BGSCharacterMorph_Transform;
struct Type3_8;

struct BGSCharacterMorph_FacialBoneRegion
{
	char pad00[0x88];
	unsigned int uiID;
};

struct Object
{
	BGSCharacterMorph_Transform* ktransform;
	Type3_8* __this;
};

struct BGSCharacterMorph_Transform
{
	float kPosition_x;
	float kPosition_y;
	float kPosition_z;
	float kRotation_x;
	float kRotation_y;
	float kRotation_z;
	float kScale_x;
	float kScale_y;
	float kScale_z;
};

struct Type3_8
{
	char pad00[0x60];
	unsigned __int64 u60;
};

float BSRandom_FloatNeg1To1();
void TESNPC_SetFacialBoneRegionTransform(unsigned __int64, unsigned int, BGSCharacterMorph_Transform*);

unsigned int ChargenUtils_lambda_3a03efb2_operator_call(Object* apThis, BGSCharacterMorph_FacialBoneRegion* apRegion)
{
	float floatNeg1To = BSRandom_FloatNeg1To1();
	apThis->ktransform->kPosition_x = floatNeg1To;
	float floatNeg1To2 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kPosition_y = floatNeg1To2;
	float floatNeg1To3 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kPosition_z = floatNeg1To3;
	float floatNeg1To4 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kRotation_x = floatNeg1To4;
	float floatNeg1To5 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kRotation_y = floatNeg1To5;
	float floatNeg1To6 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kRotation_z = floatNeg1To6;
	float floatNeg1To7 = BSRandom_FloatNeg1To1();
	apThis->ktransform->kScale_z = floatNeg1To7;
	apThis->ktransform->kScale_y = floatNeg1To7;
	apThis->ktransform->kScale_x = floatNeg1To7;
	TESNPC_SetFacialBoneRegionTransform(apThis->__this->u60, apRegion->uiID, apThis->ktransform);
	return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_3a03efb2_operator_call

// @f4 0x140cb1b10  game/misc/ChargenUtils.cpp:2002
namespace ns_ChargenUtils_lambda_842d50aa_operator_call {
class TESForm;

class FormOrder
{
public:
    int BGSListForm_GetItemIndex(const TESForm* form) const;
};

// Orders two forms by their position in the referenced list; missing forms sort first.
struct FormOrderCompare
{
    const FormOrder* const* psortedOptionList;

    int ChargenUtils_lambda_842d50aa_operator_call(const TESForm* first, const TESForm* second) const;
};

int FormOrderCompare::ChargenUtils_lambda_842d50aa_operator_call(const TESForm* apForm1, const TESForm* apForm2) const
{
    int uifind1 = apForm1 ? (*psortedOptionList)->BGSListForm_GetItemIndex(apForm1) : -2;
    int secondIndex = apForm2 ? (*psortedOptionList)->BGSListForm_GetItemIndex(apForm2) : -2;
    if (uifind1 < secondIndex)
        return -1;
    return uifind1 > secondIndex;
}
}   // namespace ns_ChargenUtils_lambda_842d50aa_operator_call

// @f4 0x140cb1bb0  game/misc/ChargenUtils.cpp:2063
namespace ns_ChargenUtils_lambda_ba2194f8_operator_call {
// addr: 0x140cb1bb0
// src: public symbol name, PC_PDB_2019 0x140cb1bb0

class TESRace;

class TESCondition
{
public:
    bool TESCondition_IsTrue_TESObjectREFR(TESObjectREFR* apRef, TESObjectREFR* apTarget) const;
};

class BGSHeadPart
{
public:
    bool BGSHeadPart_IsPlayable();
    bool BGSHeadPart_GetIsValidForRace(TESRace* apRace) const;

private:
    char cPad0[0x70];

public:
    char cFlags;                        // 0x070
    int  eType;                         // 0x074

private:
    char cPad1[0x168 - 0x078];

public:
    TESCondition kCondition;            // 0x168
};

bool BGSHeadPart_GetMustHeadPartBeUnique(int aiValue);

// One per-type list of head parts: an inline heap allocator followed by the element count.
struct HeadPartList
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

// The head part lists of one character, one list per head part type.
class BGSChargenUtils
{
public:
    char cPad0[0x58];
    TESObjectREFR* rTargetActor;                // 0x058
    char cPad1[0x98 - 0x60];
    HeadPartList kParts[25];            // 0x098
    char cPad2[0x519 - (0x98 + 25 * 0x18)];

    bool bPlayableOnly;               // 0x519
};

class Functor
{
public:
    int ChargenUtils_lambda_ba2194f8_operator_call(BGSHeadPart* apPart);

private:
    TESRace*& prace;                   // 0x00
    int& esex;                      // 0x08
    BGSChargenUtils* __this;      // 0x10
    TESObjectREFR*& apVendor;              // 0x18
};

static inline bool AddPartX(HeadPartList& kList, BGSHeadPart* apPart)
{
    const uint32_t uiCapacity = kList.allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
    const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart*));
    if (uiIndex == (uint32_t)-1)
        return false;
    BGSHeadPart** ppSlot = reinterpret_cast<BGSHeadPart**>(kList.allocator.data) + uiIndex;
    if (ppSlot)
        *ppSlot = apPart;
    return true;
}

int Functor::ChargenUtils_lambda_ba2194f8_operator_call(BGSHeadPart* apForm)
{
    int bResult = 1;
    if (BGSHeadPart_GetMustHeadPartBeUnique(apForm->eType) && apForm->BGSHeadPart_GetIsValidForRace(prace))
    {
        bool bFits;
        if (!esex)
            bFits = !(((unsigned int)apForm->cFlags >> 2) & 1);
        else
            bFits = !(((unsigned int)apForm->cFlags >> 1) & 1);
        if (bFits && (!__this->bPlayableOnly || (apForm->BGSHeadPart_IsPlayable() && apForm->kCondition.TESCondition_IsTrue_TESObjectREFR(__this->rTargetActor, apVendor))))
        {
            HeadPartList& kList = __this->kParts[apForm->eType];
            const uint32_t uiCapacity = kList.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
            const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart*));
            if (uiIndex != (uint32_t)-1)
            {
                BGSHeadPart** ppSlot = reinterpret_cast<BGSHeadPart**>(kList.allocator.data) + uiIndex;
                if (ppSlot)
                    *ppSlot = apForm;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ChargenUtils_lambda_ba2194f8_operator_call

// @f4 0x140cb1cc0  game/misc/ChargenUtils.cpp:2097
namespace ns_ChargenUtils_lambda_e31c5500_operator_call {
// The axis-mapping lambda of the character generator: reads one axis from a string such as "x", "-Y" or "z".
struct lambda_e31c5500fd32bcae62008a944175aa26
{
    bool operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const;
};

// True when the string exists and is not empty.
static __forceinline bool HasText(const char* apString)
{
    return apString && *apString;
}

// src: PC_PDB_2019 0x140cb1cc0
// Lower-case letters name the first three axes and upper-case the next three; a leading '-' flips the axis. Returns
// whether the axis read differs from the default for that entry. An absent or empty string leaves the default.
// Q14: the null-or-empty test goes through the inlined HasText helper and the empty case falls into the common
// return: written as one condition with an early return the compiler folds the return value instead of reading it.
bool lambda_e31c5500fd32bcae62008a944175aa26::operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const
{
    bool bremapped = false;
    if (!HasText(apStringToParse))
    {
        arAxes[aeAxisEntry] = aeAxisEntry;
    }
    else
    {
        unsigned int auiAlphaCharacterPos = (*apStringToParse == '-') ? 1 : 0;
        char calphaCharacter = apStringToParse[auiAlphaCharacterPos];
        int iAxis;
        if (calphaCharacter > 'a')
            iAxis = (char)(calphaCharacter - 'x');
        else
            iAxis = (char)(calphaCharacter - 'X');
        if (aeAxisEntry >= 3)
            iAxis += 3;
        ++iAxis;
        if (auiAlphaCharacterPos == 1)
            iAxis = -iAxis;
        arAxes[aeAxisEntry] = iAxis;
        if (iAxis != aeAxisEntry + 1)
            bremapped = true;
    }
    return bremapped;
}
}   // namespace ns_ChargenUtils_lambda_e31c5500_operator_call

// @f4 0x140cb1ff0  game/misc/ChargenUtils.cpp:2235
namespace ns_ChargenUtils_lambda_8c000339_operator_call {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString Name;
    };

    struct Region
    {
        char pad00[0x30];
        BSFixedString cAssociatedMorphGroupName;
        int AssociatedTintSlot;
        int eAssociatedHeadPartType;
        char pad40[0x48];
        unsigned int uiID;
    };
}

struct HeadPart;
struct HeadPartList : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size == 0; }
    HeadPart* const* begin() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data);
    }

    HeadPart* const* end() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data) + size;
    }
};

struct RaceChargenData
{
    char pad00[0x698];
    const HeadPartList* const* headParts[2];
};

struct ChargenNPC
{
    char pad00[0x1b8];
    const RaceChargenData* race;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& val, unsigned int seed = 0)
    {
        unsigned int crc;
        GenerateCRC(crc, static_cast<unsigned int>(val), seed);
        return crc;
    }
}

template <class Key, class Value>
struct ChargenTable;

typedef ChargenTable<unsigned int, const BGSCharacterMorph::Group*> MorphGroupTable;
typedef ChargenTable<int, unsigned int> HeadPartTable;

struct RegionVisitor;
struct HeadPartVisitor;

extern "C"
{
    unsigned int BSFixedString_QLength(const BSFixedString* string);
    int TESActorBase_GetSex(ChargenNPC* npc);
    int ChargenUtils_lambda_00ea0c62_operator_call(const HeadPartVisitor* visitor, HeadPart* part);
    bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(MorphGroupTable* table, void* entries, unsigned int crc,
                       const unsigned int& formID, const BGSCharacterMorph::Group* const& group,
                       NoOpPreviousValueFunctor& previous);
    void BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(MorphGroupTable* table);
    bool BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(HeadPartTable* table, void* entries, unsigned int crc,
                       const int& type, const unsigned int& formID, NoOpPreviousValueFunctor& previous);
    void BSTScatterTableBase_Rehash_HeadPartType(HeadPartTable* table);
}

template <class Key, class Value>
struct ChargenTable
{
    char pad00[0x20];
    void* entries;
};

struct ChargenState
{
    char pad00[0x60];
    ChargenNPC* npc;
    char pad68[0x1b8];
    MorphGroupTable morphGroupMap;
    char pad248[0x38];
    HeadPartTable headPartMap;
    char pad2a8[0x30];
    const BGSCharacterMorph::Group* const* morphGroups;
};

struct RegionVisitor
{
    const unsigned int& uigroupCount;
    ChargenState* __this;
};

struct HeadPartVisitor
{
    const BGSCharacterMorph::Region*& apRegion;
    ChargenState*& __this;
};

inline void SetAtMorph(MorphGroupTable* table, const unsigned int& key, const BGSCharacterMorph::Group* const& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(table, table->entries, crc, key, val, prev))
        BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(table);
}
inline void SetAtHeadPart(HeadPartTable* table, const int& key, const unsigned int& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(table, table->entries, crc, key, val, prev))
        BSTScatterTableBase_Rehash_HeadPartType(table);
}

// src: PC_PDB_2019 0x140cb1ff0
extern "C" int ChargenUtils_lambda_8c000339_operator_call(RegionVisitor* visitor, const BGSCharacterMorph::Region* apRegion)
{
    if (BSFixedString_QLength(&apRegion->cAssociatedMorphGroupName) != 0)
    {
        unsigned int i = 0;
        const unsigned int count = visitor->uigroupCount;
        if (count != 0)
        {
            ChargenState* state = visitor->__this;
            const BSStringPool::Entry* name = apRegion->cAssociatedMorphGroupName.pData;
            const BGSCharacterMorph::Group* const* groups = state->morphGroups;
            do
            {
                const BGSCharacterMorph::Group* pgroup = *groups;
                if (pgroup->Name.pData == name)
                {
                    unsigned int formID = apRegion->uiID;
                    SetAtMorph(&state->morphGroupMap, formID, pgroup);

                    break;
                }
                ++i;
                ++groups;
            } while (i < count);
        }
    }

    if (apRegion->AssociatedTintSlot < 0x1a)
    {
        HeadPartVisitor headPartVisitor = {apRegion, visitor->__this};
        ChargenNPC* npc = headPartVisitor.__this->npc;
        const RaceChargenData* race = npc->race;
        const int sex = TESActorBase_GetSex(npc);
        const HeadPartList* const* headParts = race->headParts[sex];
        if (headParts && *headParts)
        {
            const HeadPartList& parts = **headParts;
            HeadPart* const* part = parts.begin();
            HeadPart* const* end = parts.end();
            for (; part != end; ++part)
            {
                if (ChargenUtils_lambda_00ea0c62_operator_call(&headPartVisitor, *part) != 1)
                    break;
            }
        }
    }

    {
        const int etype = apRegion->eAssociatedHeadPartType;
        if (etype != BGSHeadPart::HeadPartCount)
        {
            unsigned int formID = apRegion->uiID;
            SetAtHeadPart(&visitor->__this->headPartMap, etype, formID);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_8c000339_operator_call

// @f4 0x140cb2280  game/misc/ChargenUtils.cpp:2380
namespace ns_ChargenUtils_lambda_1d5dc46a_operator_call {
// src: reasoned name (ChargenUtils.cpp lambda operator() from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int& crc, unsigned __int64 key, unsigned int seed);
struct ChargenArray { char pad00[0x0c]; unsigned int value; };
struct BSTScatterTableEntry { void* Key; ChargenArray* Value; BSTScatterTableEntry* pNext; };
struct BSTHashMap {
    char pad00[0x0c]; unsigned int uiSize; char pad10[8];
    BSTScatterTableEntry* pTerminator; char pad20[8]; BSTScatterTableEntry* pTable;
};
struct ChargenLambda { BSTHashMap* arrayToGroupMap; };
static inline BSTScatterTableEntry* Find(BSTHashMap* owner, void* key, unsigned int& crc)
{
    BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)key, 0);
    BSTScatterTableEntry* found = 0;
    BSTScatterTableEntry* e = owner->pTable;
    if (e) {
        e += (crc & (owner->uiSize - 1));
        if (e && e->pNext) {
            do {
                if (e->Key == key) {
                    found = e;
                    break;
                }
                e = e->pNext;
                if (!e) break;
                if (e == owner->pTerminator) break;
            } while (e);
        }
    }
    return found;
}

int ChargenUtils_lambda_1d5dc46a_operator_call(ChargenLambda const* self, ChargenArray* apArray1A, ChargenArray* apArray2A)
{
    int result = 0;
    ChargenArray* value3 = 0;
    ChargenArray* value4 = 0;
    unsigned int crc1;
    unsigned int crc2;
    BSTScatterTableEntry* f = Find(self->arrayToGroupMap, apArray1A, crc1);
    if (f) value3 = f->Value;
    f = Find(self->arrayToGroupMap, apArray2A, crc2);
    if (f) value4 = f->Value;

    if (value3 && value4) {
        unsigned int a = value3->value;
        unsigned int b = value4->value;
        if (a < b) result = -1;
        else if (a > b) result = 1;
    }
    return result;
}
}   // namespace ns_ChargenUtils_lambda_1d5dc46a_operator_call

// @f4 0x140cb23d0  game/misc/ChargenUtils.cpp:2252
namespace ns_ChargenUtils_lambda_00ea0c62_operator_call {
// The record that provides the key and the value's identifier.  src: reasoned name
struct BGSCharacterMorph_FacialBoneRegion {
    char pad00[0x38];
    int32_t AssociatedTintSlot;            // +0x38
    char pad3c[0x4c];
    int32_t uiID;          // +0x88
};

// The record that provides the compared key.  src: reasoned name
struct BGSCharacterTint_Template_Entry {
    char pad00[0x18];
    int32_t eSlot;            // +0x18
};

// The request parameters.  src: reasoned name
struct Params {
    BGSCharacterMorph_FacialBoneRegion** apRegion;          // +0x00
    void**  __this;          // +0x08
};

// The context the request is stored into.  src: reasoned name
struct BGSCharacterTint_Template_Group {
    char pad00[0x10];
    BGSCharacterTint_Template_Entry** EntriesA_pBuffer;          // +0x10
    char pad18[0x08];
    uint32_t EntriesA_iSize;         // +0x20
};

// The hash set the request is inserted into.  src: reasoned name
struct Container {
    char pad00[0x20];
    void* pTable;            // +0x20
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, int32_t value, int32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(void* self, void* table, uint32_t hash, int32_t* value,
                              void* keyOwner, void* inserted);
extern "C" void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(void* self);

// Hashes one 32-bit value with the shared hash routine.  src: reasoned name
static inline uint32_t Hash(int32_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, value, 0);
    return hash;
}

// Inserts the request's value into the context's hash set.  src: reasoned name
int ChargenUtils_lambda_00ea0c62_operator_call(Params* params, BGSCharacterTint_Template_Group* apGroup)
{
    if (!(apGroup->EntriesA_iSize <= 0u)) {
        BGSCharacterMorph_FacialBoneRegion* inner = *params->apRegion;
        BGSCharacterTint_Template_Entry* other = *apGroup->EntriesA_pBuffer;
        if (other->eSlot != inner->AssociatedTintSlot)
            return BSContainer::Continue;

        Container* set = (Container*)((char*)*params->__this + 0x250);
        int32_t value = inner->uiID;
        uint32_t hash = Hash(value);

        uint8_t inserted;
        while (!BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(set, set->pTable, hash, &value, &apGroup, &inserted))
            BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(set);

        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_00ea0c62_operator_call

// @f4 0x140cb24e0  game/misc/ChargenUtils.cpp:2448
namespace ns_ChargenUtils_lambda_ff875f0b_operator_call {
struct lambda_ff875f0b { BSFaceGenNiNode** phead; BGSChargenUtils* __this; };   // the members used here

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHead(void* a, void* b, void* c, void* d, float e);

extern "C" int ChargenUtils_lambda_ff875f0b_operator_call(lambda_ff875f0b* self, void* arName, float afDelta)
{
    void* r8 = self->__this;
    void* rdx = self->phead;
    rdx = *reinterpret_cast<void**>(rdx);
    r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x60);
    BSFaceGenManager_ApplyCharGenMorphToHead(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, rdx, r8, arName, afDelta);
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_ff875f0b_operator_call

// @f4 0x140cb2540  game/misc/ChargenUtils.cpp:2506
namespace ns_ChargenUtils_lambda_baecf9f4_operator_call {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern uint32_t uiMaxNumberFaceGenDetailsTextures_uValue_str;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject {
public:
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    NiRefObject(uint32_t id, uint32_t a, bool b) throw();

    virtual void Slot0() throw();
    virtual void DeleteThis() throw();

    volatile long m_uiRefCount;         // 0x08
    char pad0c[0x78 - 0xc];
};

struct Request {
    int i;
};

void ChargenUtils_lambda_baecf9f4_operator_call(Request* request, NiRefObject** aspTexture)
{
    NiRefObject* object = new NiRefObject(uiMaxNumberFaceGenDetailsTextures_uValue_str, 1, request->i == 1);
    NiRefObject* old = *aspTexture;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
        *aspTexture = object;
        if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_ChargenUtils_lambda_baecf9f4_operator_call

// @f4 0x140cb25f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChargenUtils_lambda_59ca4cf5_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ChargenUtils_lambda_59ca4cf5_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ChargenUtils_lambda_59ca4cf5_operator_call

// @f4 0x140cb2670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ChargenUtils_lambda_a5562af7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ChargenUtils_lambda_a5562af7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ChargenUtils_lambda_a5562af7_operator_call

// @f4 0x140cb2730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChargenUtils_lambda_30ad0095_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ChargenUtils_lambda_30ad0095_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ChargenUtils_lambda_30ad0095_operator_call

// @f4 0x140cb2750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChargenUtils_lambda_30ad0095_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ChargenUtils_lambda_30ad0095_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ChargenUtils_lambda_30ad0095_helper_func_cdecl

// @f4 0x140cb27a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChargenUtils_lambda_972f113a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ChargenUtils_lambda_972f113a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ChargenUtils_lambda_972f113a_operator_call

// @f4 0x140cb27f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ChargenUtils_lambda_972f113a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ChargenUtils_lambda_972f113a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ChargenUtils_lambda_972f113a_helper_func_cdecl

// @f4 0x140cb2890  game/ai/AIProcess.h:1441
namespace ns_ChargenUtils_lambda_c9d60f97_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ChargenUtils_lambda_c9d60f97_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ChargenUtils_lambda_c9d60f97_operator_call

// @f4 0x140cb28d0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ChargenUtils_lambda_2eb24667_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140cb29f0  game/ai/AIProcess.h:1441
namespace ns_ChargenUtils_lambda_00ef01ce_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ChargenUtils_lambda_00ef01ce_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ChargenUtils_lambda_00ef01ce_operator_call

// @f4 0x140cb2a20  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_NiTexture_BSTextureDB {
// Texture entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x140cb2a20

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct TextureEntry;
struct BSResource_REntryCache;

extern TextureEntry BSResource_REntryCache_deadbeef_NiTexture;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor_BSResourceEntryDB(TextureEntry* entry, const ID& id);
TextureEntry** BSResource_REntryCache_Search_NiTexture(const BSResource_REntryCache* cache, const ID& id, const TextureEntry* tombstone);
TextureEntry* BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(BSResource_REntryCache* cache, const ID& id);
void BSResource_REntryCache_RemoveTombstones_NiTexture(BSResource_REntryCache* cache);

struct TextureEntry {
    ID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t texture;
    uint64_t loadState;
    uint32_t flags;

    TextureEntry* Construct(const ID& arID)
    {
        BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID);
        texture = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(TextureEntry** appTable, uint32_t auiSize, TextureEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct BSResource_REntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    TextureEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void AcquireReadCtrl(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    TextureEntry* BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(const ID& arID, void (&arFunctor)(const TextureEntry&));
};

TextureEntry* BSResource_REntryCache::BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(const ID& arID, void (&arFunctor)(const TextureEntry&))
{
    TextureEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        AcquireReadCtrl(kWait);
        TextureEntry** ppresult = BSResource_REntryCache_Search_NiTexture(this, arID, &BSResource_REntryCache_deadbeef_NiTexture);
        uint32_t uiTombstone = 0;
        if (ppresult) {
            TextureEntry* pExisting = *ppresult;
            uiTombstone = pExisting == &BSResource_REntryCache_deadbeef_NiTexture;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones_NiTexture(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppresult = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            TextureEntry** ppNewTable = static_cast<TextureEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(TextureEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(TextureEntry*));
            for (uint32_t ui = 0; ui < TableSize; ++ui) {
                TextureEntry* pOld = ppTable[ui];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_NiTexture)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(TextureEntry));
            pEntry = pMemory ? static_cast<TextureEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace ns_BSResource_REntryCache_Acquire_NiTexture_BSTextureDB

// @f4 0x140cb2db0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_bca97883 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_NiTexture(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(p, arID);
            p->pNext = 0;
            p->Data.m_pObject = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_NiTexture;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x140cb2db0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_NiTexture);
        if (ppSlot) {
            TEntry* pentry = *ppSlot;
            uint32_t isTombstone = (pentry == &BSResource_REntryCache_deadbeef_NiTexture);
            if (!isTombstone && pentry) {
                pentry->Ctrl.Increment();
                pResult = pentry;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_NiTexture(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t ui = 0; ui < TableSize; ++ui) {
                TEntry* pOld = ppTable[ui];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_NiTexture) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_bca97883

// @f4 0x140cb3160  bscore/BSTArray.inl:629
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add_std_nullptr_t(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (iindex != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + iindex;
        if (slot) {
            *slot = 0;
        }
    }
    return iindex;
}

// @f4 0x140cb31c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils

// @f4 0x140cb3220  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_1d5dc46a {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int ChargenUtils_lambda_1d5dc46a_operator_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && ChargenUtils_lambda_1d5dc46a_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && ChargenUtils_lambda_1d5dc46a_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_1d5dc46a

// @f4 0x140cb3310  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSColorForm {
// src: PC_PDB_2019 0x140cb3310


class BGSColorForm : public TESForm {
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ColorListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSColorForm* apColor) const
	{
		if (apColor)
			return rpList->GetItemIndex(apColor);
		return -2;
	}

	int operator()(BGSColorForm* apLeft, BGSColorForm* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& pivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], pivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], pivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSColorForm*, ColorListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSColorForm*, BSTArrayHeapAllocator>&, const ColorListOrderFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BGSColorForm

// @f4 0x140cb3490  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSHeadPart {
// src: PC_PDB_2019 0x140cb3490


class BGSHeadPart : public TESForm {
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct HeadPartListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSHeadPart* apHeadPart) const
	{
		if (apHeadPart)
			return rpList->GetItemIndex(apHeadPart);
		return -2;
	}

	int operator()(BGSHeadPart* apLeft, BGSHeadPart* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& pivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], pivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], pivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSHeadPart*, HeadPartListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>&, const HeadPartListOrderFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BGSHeadPart

// @f4 0x140cb3610  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_Group {
struct BGSCharacterTint_Template_Group {
    uint8_t pad00[0xc];
    uint32_t ChargenIndex;               // 0x0c
};

struct ItemArray {
    BGSCharacterTint_Template_Group** data;
    uint32_t capacity;
    uint32_t size;
};

struct ItemCompare {
    int operator()(const BGSCharacterTint_Template_Group* a, const BGSCharacterTint_Template_Group* b) const
    {
        if (a->ChargenIndex < b->ChargenIndex)
            return -1;
        if (a->ChargenIndex > b->ChargenIndex)
            return 1;
        return 0;
    }
};

template <class T>
inline void Swap(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// Quicksort partition step around the item at `lo`; returns the pivot's final index.
uint32_t ArrayPartitionRecursive_Group(ItemArray& arArray, ItemCompare arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint64_t first = aiLowIndex;
    BGSCharacterTint_Template_Group*& pivot = arArray.data[first];
    while (aiLowIndex < aiHighIndex) {
        while (aiLowIndex < aiHighIndex && arFunctor(arArray.data[aiHighIndex], pivot) > 0)
            --aiHighIndex;
        while (aiLowIndex < aiHighIndex && arFunctor(arArray.data[aiLowIndex], pivot) <= 0)
            ++aiLowIndex;
        if (aiLowIndex < aiHighIndex)
            Swap(arArray.data[aiLowIndex], arArray.data[aiHighIndex]);
    }
    BGSCharacterTint_Template_Group** a = &arArray.data[first];
    BGSCharacterTint_Template_Group** b = &arArray.data[aiHighIndex];
    BGSCharacterTint_Template_Group* tmp = *a;
    *a = *b;
    *b = tmp;
    return aiHighIndex;
}
}   // namespace ns_ArrayPartitionRecursive_Group

// @f4 0x140cb36e0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_1d5dc46a {
unsigned int ArrayPartitionRecursive_lambda_1d5dc46a(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_1d5dc46a(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive_lambda_1d5dc46a(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition != 0) {
            ArrayQuickSortRecursive_lambda_1d5dc46a(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_1d5dc46a

// @f4 0x140cb3770  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSColorForm {
unsigned int ArrayPartitionRecursive_BGSColorForm(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BGSColorForm(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive_BGSColorForm(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition != 0) {
            ArrayQuickSortRecursive_BGSColorForm(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSColorForm

// @f4 0x140cb3800  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSHeadPart {
unsigned int ArrayPartitionRecursive_BGSHeadPart(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BGSHeadPart(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive_BGSHeadPart(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition != 0) {
            ArrayQuickSortRecursive_BGSHeadPart(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSHeadPart

// @f4 0x140cb3890  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_Group {
unsigned int ArrayPartitionRecursive_Group(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_Group(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive_Group(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition != 0) {
            ArrayQuickSortRecursive_Group(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_Group

// @f4 0x140cb3920  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSCharacterMorph_Group_ChargenUtils: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSCharacterMorph_Group_ChargenUtils(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140cb3940  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSCharacterMorph_Group_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSCharacterMorph_Group_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSCharacterMorph_Group_BSIntToType

// @f4 0x140cb3960  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_ChargenUtils: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_ChargenUtils(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140cb3980  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSTArray_BGSCharacterTint_Template_Entry_uint_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSTArray_BGSCharacterTint_Template_Entry_uint_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSTArray_BGSCharacterTint_Template_Entry_uint_BSIntToType

// @f4 0x140cb39a0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator {
// ClearArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Entry
{
public:
    virtual ~Entry();
};

struct ItemArray
{
    Entry** begin() { return base.size == 0 ? 0 : static_cast<Entry**>(allocator.data); }
    Entry** end() { return base.size == 0 ? 0 : static_cast<Entry**>(allocator.data) + base.size; }

    void ClearArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (Entry* item : *this)
        delete item;
    if (allocator.data)
    {
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator

// @f4 0x140cb3a30  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSCharacterTint {
void BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2(layout::BSTArray_BSTArray_Entry*, uint64_t*);
void BSTArrayHeapAllocator_Deallocate(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ClearArray_BGSCharacterTint(layout::BSTArray_BSTArray_Entry* arArray, uint8_t abFreeMemory)
{
    uint64_t deleter;
    BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2(arArray, &deleter);
    char* value2 = reinterpret_cast<char*>(arArray->pBuffer);
    if (value2 != 0) {
        if (abFreeMemory != 0) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<char*>(arArray));
        }
        arArray->iSize = 0;
    }
}
}   // namespace ns_ClearArray_BGSCharacterTint

// @f4 0x140cb3de0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BGSColorForm*,BGSColorForm*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils

// @f4 0x140cb3e30  bscore/bstarrayalg.h:197
namespace ns_Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils_2 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils_2(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BGSColorForm*,BGSColorForm const*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSColorForm_ArrayEqualFunctor_BSTArray_ChargenUtils_2

// @f4 0x140cb3e80  bscore/bstarrayalg.h:220
namespace ns_Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils {
struct BSTArray_BGSColorForm_ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils(BSTArray_BGSColorForm_ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils

// @f4 0x140cb3ed0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils_2 {
struct BSTArray_BGSColorForm_ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils_2(BSTArray_BGSColorForm_ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSColorForm_BSTArrayHeapAllocator_BGSColorForm_ChargenUtils_2

// @f4 0x140cb3f20  bscore/bstarrayalg.h:197
namespace ns_Find_BGSCharacterTint_Template_Group_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSCharacterTint_Template_Group_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BGSCharacterTint::Template::Group const*,BGSCharacterTint::Template::Group const*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterTint_Template_Group_ArrayEqualFunctor

// @f4 0x140cb3f70  bscore/bstarrayalg.h:220
namespace ns_Find_BGSCharacterTint_Template_Group_BSTArray {
struct BSTArray_BGSCharacterTint_Template_Group_ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BGSCharacterTint_Template_Group_BSTArray(BSTArray_BGSCharacterTint_Template_Group_ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterTint_Template_Group_BSTArray

// @f4 0x140cb3fc0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils {
class Entry
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Entry** begin() const { return empty() ? 0 : data; }
    Entry** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils();

    Entry** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils()
{
    for (Entry* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils

// @f4 0x140cb4020  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x140cb4020
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace ns_BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2

// @f4 0x140cb40e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_00ea0c62 {
struct Item;
struct Context;

uint32_t ChargenUtils_lambda_00ea0c62_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_00ea0c62(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = ChargenUtils_lambda_00ea0c62_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_00ea0c62

// @f4 0x140cb4150  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_3a03efb2 {
struct Item;
struct Context;

uint32_t ChargenUtils_lambda_3a03efb2_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_3a03efb2(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = ChargenUtils_lambda_3a03efb2_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_3a03efb2

// @f4 0x140cb41c0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_5214f09a {
struct Item;
struct Context;

uint32_t ChargenUtils_lambda_5214f09a_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_5214f09a(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = ChargenUtils_lambda_5214f09a_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5214f09a

// @f4 0x140cb4230  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_8c000339 {
struct Item;
struct Context;

uint32_t ChargenUtils_lambda_8c000339_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_8c000339(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = ChargenUtils_lambda_8c000339_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8c000339

// @f4 0x140cb42b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c78a9c10 {
struct BGSCharacterMorph
{
    struct Transform;
};

class TESNPC
{
public:
    void SetFacialBoneRegionTransform(unsigned int region, const BGSCharacterMorph::Transform& transform);
};

struct BoneRegion
{
    uint8_t unknown000[0x88];
    uint32_t unknown088;
};

struct BGSChargenUtils
{
    uint8_t unknown000[0x60];
    TESNPC* pTargetNPC;
};

struct FacialData
{
    BGSChargenUtils* __this;
    BGSCharacterMorph::Transform* ktransform;
};

struct BSTArray_BGSCharacterMorph_FacialBoneRegion_ptr
{
    BoneRegion** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_ForEach_lambda_c78a9c10(BSTArray_BGSCharacterMorph_FacialBoneRegion_ptr* regionArray, FacialData* functor)
{
    BoneRegion** current = regionArray->iSize == 0 ? 0 : regionArray->pBuffer;
    BoneRegion** end = regionArray->iSize == 0 ? 0 : regionArray->pBuffer + regionArray->iSize;
    for (; current != end; ++current)
    {
        functor->__this->pTargetNPC->SetFacialBoneRegionTransform((*current)->unknown088, *functor->ktransform);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_c78a9c10

// @f4 0x140cb43c0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_ba2194f8 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ChargenUtils_lambda_ba2194f8_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && ChargenUtils_lambda_ba2194f8_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_ba2194f8

// @f4 0x140cb4440  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a826d946 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        uint32_t Key;
        float Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a826d9467652dd06118a827192ed2c7d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_a826d946(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_a826d9467652dd06118a827192ed2c7d_: the work done on each entry (its type has no name in C++).
struct Worka826d946 {
    // _lambda_a826d9467652dd06118a827192ed2c7d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult ChargenUtils_lambda_a826d946_operator_call(uint32_t& key, float& value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return ChargenUtils_lambda_a826d946_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_a826d946<Worka826d946>(Worka826d946& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a826d946

// @f4 0x140cb44e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ff875f0b {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class TESNPC;
class BSFaceGenManager
{
public:
    void ApplyCharGenMorphToHead(BSFaceGenNiNode* apFaceNode, const TESNPC* apNPC, const BSFixedString& arMorph, float afValue);
};
// The face-gen manager singleton (unnamed in the symbol map).
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

// src: reasoned layout (only the NPC at +0x60 is used here)
struct BGSChargenUtils
{
    char cData[0x60];
    const TESNPC* pTargetNPC;
};

// The lambda passed to ForEach (captures the face node and the target by reference): apply every morph.
struct ApplyMorphFunctor
{
    BSContainer::ForEachResult operator()(const BSFixedString& arMorph, const float& afValue) const
    {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->ApplyCharGenMorphToHead(phead, __this.pTargetNPC, arMorph, afValue);
        return BSContainer::Continue;
    }
    BSFaceGenNiNode*& phead;
    const BGSChargenUtils& __this;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<const BSFixedString&, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSFixedString&>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BSFixedString&, float, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<ApplyMorphFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140cb44e0
void BSTScatterTableBase_ForEachImpl_lambda_ff875f0b(const TargetTable* apTable, const ApplyMorphFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ff875f0b

// @f4 0x140cb46d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils {
struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(BSTScatterTableEntry* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils

// @f4 0x140cb4740  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2 {
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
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
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2

// @f4 0x140cb47b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils {
struct BSTScatterTableEntry
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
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
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils

// @f4 0x140cb4820  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils {
struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(BSTScatterTableEntry* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils

// @f4 0x140cb4890  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ChargenUtils {
class BGSChargenUtils {
public:
    struct AxisRemappingData {
        int remappedAxes[6];
    };
};

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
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

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<unsigned int, BGSChargenUtils::AxisRemappingData,
                             BSTScatterTableDefaultKVStorage> ScatterEntry;
typedef BSTScatterTableTraits<unsigned int, BGSChargenUtils::AxisRemappingData,
                             BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x140cb4890
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const unsigned int& aKey,
                                                BGSChargenUtils::AxisRemappingData& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ChargenUtils

// @f4 0x140cb4980  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_Group {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSCharacterMorph_Group(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_Group

// @f4 0x140cb4a40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Group {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Group(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Group

// @f4 0x140cb4b00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSChargenUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the main heap, initialising the heap on first use.
inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

// Value part of a scatter-table entry (seven dwords at +0x04).
struct ScatterValue {
    uint32_t unk00; // +0x04 in the entry
    uint32_t unk04; // +0x08
    uint32_t unk08; // +0x0C
    uint32_t unk0C; // +0x10
    uint32_t unk10; // +0x14
    uint32_t unk14; // +0x18
    uint32_t unk18; // +0x1C
};

// One 0x28-byte scatter-table entry: key, value, chain link (0 when the slot is empty).
struct BSTScatterTableEntry {
    uint32_t key;       // +0x00
    ScatterValue value; // +0x04
    BSTScatterTableEntry* pNext; // +0x20
};

typedef void (*ScatterEntryVisitor)(uint32_t* key, ScatterValue* value);

// Scatter table keyed by a dword.
struct BSTScatterTableBase {
    uint32_t unk00;         // +0x00
    uint32_t uiSize;      // +0x04
    uint32_t uiFree;     // +0x08
    uint32_t uiLastFree;          // +0x0C
    BSTScatterTableEntry* pTerminator; // +0x10
    void* unk18;            // +0x18
    BSTScatterTableEntry* pTable;  // +0x20

    void BSTScatterTableBase_KillTable_BGSChargenUtils(ScatterEntryVisitor visit, bool freeMemory);
};

// Passes every used entry to visit and empties it, then optionally frees the entry block.
void BSTScatterTableBase::BSTScatterTableBase_KillTable_BGSChargenUtils(ScatterEntryVisitor aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = pTable;
    if (pentry) {
        uint32_t uisize = uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            FreeMemory(pTable);
            uiSize = 0;
            pTable = 0;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSChargenUtils

// @f4 0x140cb4bc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_LooksMenuEvent {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType
{
    unsigned int Key;
    unsigned int Value;
    void *pNext;
};

struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void *pTerminator;
    void *unk18;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType *pTable;

    void BSTScatterTableBase_KillTable_LooksMenuEvent(void (*callback)(BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void BSTScatterTableBase::BSTScatterTableBase_KillTable_LooksMenuEvent(void (*aFunctor)(BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType *, unsigned int *), unsigned char abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType *pentry = this->pTable;

    if (pentry != 0) {
        unsigned int uisize = this->uiSize;
        while (uisize != 0) {
            --uisize;
            if (pentry->pNext != 0) {
                aFunctor(pentry, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }

        if (abFreeMemory) {
            void *block = this->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->uiSize = 0;
            this->pTable = 0;
        }
    } else {
        this->uiSize = 0;
    }

    unsigned int c = this->uiSize;
    this->uiFree = c;
    this->uiLastFree = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_LooksMenuEvent

// @f4 0x140cb4c80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils

// @f4 0x140cb4d40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Entry {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Entry(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Template_Entry

// @f4 0x140cb4e00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_float {
struct BSTScatterTableEntry_BSFixedString_ptr_float
{
    void* Key;
    uint64_t value;
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    BSTScatterTableEntry_BSFixedString_ptr_float* pTable;
};

typedef void (*EntryCallback)(void* key, uint64_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

void BSTScatterTableBase_KillTable_BSFixedString_float(BSTScatterTableBase* map, EntryCallback aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_ptr_float* entry = map->pTable;
    if (entry != 0) {
        for (uint32_t uisize = map->uiSize; uisize-- != 0;) {
            if (entry->pNext != 0) {
                aFunctor(entry->Key, &entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory) {
            entry = map->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->uiSize = 0;
            map->pTable = 0;
        }
    } else {
        map->uiSize = 0;
    }
    map->uiFree = map->uiSize;
    map->uiLastFree = map->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_float

// @f4 0x140cb4ec0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2 {
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    BSTScatterTableEntry* pTable;
};

extern void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(BSTScatterTableBase* container, int aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* entries = container->pTable;
    if (entries) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    void* data = entry->Value;
                    if (data) {
                        BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* storage = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2

// @f4 0x140cb4fc0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_Entry {
uint32_t ArrayPartitionRecursive_lambda_1d5dc46a(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_1d5dc46a(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_Entry(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_1d5dc46a(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_1d5dc46a(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_1d5dc46a(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_Entry

// @f4 0x140cb5040  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSColorForm_lambda_842d50aa_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_BGSColorForm(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BGSColorForm(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSColorForm_lambda_842d50aa_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BGSColorForm(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BGSColorForm(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BGSColorForm(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSColorForm_lambda_842d50aa_BSTArrayHeapAllocator

// @f4 0x140cb50c0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSHeadPart_lambda_842d50aa_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_BGSHeadPart(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BGSHeadPart(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSHeadPart_lambda_842d50aa_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BGSHeadPart(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BGSHeadPart(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BGSHeadPart(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSHeadPart_lambda_842d50aa_BSTArrayHeapAllocator

// @f4 0x140cb5140  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_Group {
uint32_t ArrayPartitionRecursive_Group(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_Group(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_Group(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_Group(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_Group(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_Group(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_Group

// @f4 0x140cb5340  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entry, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pentry = BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor

// @f4 0x140cb54b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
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

extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group(BSTScatterTableKernel* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry* entry, BSTScatterTableEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* start, const uint32_t* key)
{
    BSTScatterTableEntry* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor

// @f4 0x140cb57c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor {

struct BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* BSTScatterTableKernel_GetNewEntry_LooksMenuEvent(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entry, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* next, const uint32_t* key, const uint32_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* freeEntry = BSTScatterTableKernel_GetNewEntry_LooksMenuEvent(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                        pcoll->pNext = freeEntry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

}   // namespace ns_BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor

// @f4 0x140cb5930  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_Preset(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Preset(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils

// @f4 0x140cb5aa0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils

// @f4 0x140cb5c10  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSFixedString_float(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_float_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSFixedString_float(table);
    }
}

// @f4 0x140cb5ca0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableKernel

// @f4 0x140cb5d30  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSCharacterTint_ChargenUtils {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSCharacterTint_ChargenUtils(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSCharacterTint_ChargenUtils

// @f4 0x140cb5dc0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSChargenUtils(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSChargenUtils(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableKernel

// @f4 0x140cb5e50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_LooksMenuEvent(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_LooksMenuEvent(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableKernel

// @f4 0x140cb5ee0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils {
void BSTScatterTableBase_Rehash_Preset(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Preset(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils

// @f4 0x140cb5f70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils {
void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils

// @f4 0x140cb6020  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSCharacterTint_Template {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSCharacterTint_Template(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSCharacterTint_Template

// @f4 0x140cb6040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ChargenCharacterUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ChargenCharacterUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ChargenCharacterUpdateEvent

// @f4 0x140cb6060  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_ChargenUtils {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_ChargenUtils(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_ChargenUtils

// @f4 0x140cb6080  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor_ChargenUtils {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor_ChargenUtils(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor_ChargenUtils

// @f4 0x140cb60a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_ChargenUtils {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_ChargenUtils(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_ChargenUtils

// @f4 0x140cb60c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_uint {
void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// An array of 32-byte records, built on the stack or inside another object.
class RecordArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Builds the array with room for the requested number of records and returns it.
RecordArray* BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_uint(RecordArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->base, &reserve, aiReserveSize, 32);
    return array;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140cb6280  bscore/bstevent.h:126
namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_ChargenCharacterUpdateEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_ChargenCharacterUpdateEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_ChargenCharacterUpdateEvent::BSTEventSource_ChargenCharacterUpdateEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_ctor

// @f4 0x140cb64b0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_NiTexture {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_NiTexture(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_NiTexture

// @f4 0x140cb69f0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_NiPointer_NiTexture_BSTextureDB {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_NiPointer_NiTexture_BSTextureDB(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_NiPointer_NiTexture_BSTextureDB

// @f4 0x140cb6ab0  game/misc/ChargenUtils.h:306
namespace ns_BGSChargenUtils_UndoData_ctor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct UndoData
{
    uint32_t eType;
    uint32_t uiTargetID;
    uint32_t fFeatureModifier;
    uint32_t uiFeatureIndex;
    uint8_t unknown010[0x18];
    BSTArrayHeapAllocator unknown028;
    BSTArrayBase unknown038;
    uint8_t unknown03c[0x10];
    uint32_t MorphSliderValues_uiSize;
    uint32_t MorphSliderValues_uiFree;
    uint32_t MorphSliderValues_uiLastFree;
    const char* MorphSliderValues_pTerminator;
    uint8_t unknown060[0x8];
    void* MorphSliderValues_pTable;
};

extern "C" const char BSTScatterTableKernel_deadbeef_uint_float[];

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

UndoData* BGSChargenUtils_UndoData_ctor(UndoData* object)
{
    BSTArrayHeapAllocator* allocator = &object->unknown028;
    uint32_t zero = 0;
    BSTArrayBase* base = &object->unknown038;

    object->eType = 8;
    object->uiTargetID = 0xffffffff;
    object->uiFeatureIndex = 0xffffffff;
    object->fFeatureModifier = zero;

    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(base);

    if (allocator->data != nullptr)
        base->size = zero;

    base->size = zero;
    object->MorphSliderValues_uiSize = zero;
    object->MorphSliderValues_uiFree = zero;
    object->MorphSliderValues_uiLastFree = zero;
    object->MorphSliderValues_pTable = nullptr;
    object->MorphSliderValues_pTerminator = BSTScatterTableKernel_deadbeef_uint_float;
    return object;
}
}   // namespace ns_BGSChargenUtils_UndoData_ctor

// @f4 0x140cb6b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSCharacterTint_Template {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSCharacterTint_Template();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::BSTArray_dtor_BGSCharacterTint_Template()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSCharacterTint_Template

// @f4 0x140cb6b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ChargenCharacterUpdateEvent {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ChargenCharacterUpdateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkChargenCharacterUpdateEventPtrArray::BSTArray_dtor_ChargenCharacterUpdateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ChargenCharacterUpdateEvent

// @f4 0x140cb6bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_ChargenUtils {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_ChargenUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterMorph_GroupPtrArray::BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_ChargenUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_ChargenUtils

// @f4 0x140cb6bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor_ChargenUtils {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor_ChargenUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor_ChargenUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor_ChargenUtils

// @f4 0x140cb6c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor_ChargenUtils {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor_ChargenUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor_ChargenUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor_ChargenUtils

// @f4 0x140cb6d60
namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_ChargenCharacterUpdateEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ChargenCharacterUpdateEvent_dtor(BSTEventSource_ChargenCharacterUpdateEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_dtor

// @f4 0x140cb6ee0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_NiTexture {
// One block of the arena: 128 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    void* cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    void** pCurrAddPos;        // 28
    void** pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArena* arena);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->pHead = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_NiTexture(BSTObjectArena* arena)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 128) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    while (arena->pAvail) {
        BSTObjectArena_Page* next = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_NiTexture

// @f4 0x140cb7070  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_float {
// One chained hash-table slot.
struct BSTScatterTableEntry_BSFixedString_ptr_float
{
    void* Key;        // 00
    uint64_t unk08;   // 08
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t uiLastFree;    // 0C
    void* end;         // 10
    int m_version;
    int m_mask;
    BSTScatterTableEntry_BSFixedString_ptr_float* buckets;  // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(void* key, uint64_t* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_BSFixedString_float(HashTable* table)
{
    BSTScatterTableEntry_BSFixedString_ptr_float* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->pNext != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_float(entry->Key, &entry->unk08);
                entry->pNext = 0;
            }
            ++entry;
        }
        OwnedObject* block = (OwnedObject*)table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->uiLastFree = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_float

// @f4 0x140cb7130  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCharacterMorph_Group {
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

void BSTScatterTableKernel_NoOpFunctor_BGSCharacterMorph_Group(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSCharacterMorph_Group(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSCharacterMorph_Group(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSCharacterMorph_Group

// @f4 0x140cb71f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Template_Group {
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

void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Group(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSCharacterTint_Template_Group(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Group(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Template_Group

// @f4 0x140cb72b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSChargenUtils {
struct BSTScatterTableEntry_unsigned_int;
struct BSTScatterTableBase   // the members used here
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_unsigned_int* pTable;   // 0x20
};

extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BGSChargenUtils(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSChargenUtils(BSTScatterTableBase* self)
{
    uint8_t* entries = reinterpret_cast<uint8_t*>(self->pTable);
    if (entries) {
        uint32_t count = self->uiSize;
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_BGSChargenUtils(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSChargenUtils

// @f4 0x140cb7370  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_LooksMenuEvent {
struct BSTScatterTableEntry_unsigned_int;
struct BSTScatterTableBase   // the members used here
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_unsigned_int* pTable;   // 0x20
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_LooksMenuEvent(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_LooksMenuEvent(BSTScatterTableBase* self) {
    uint8_t* table = reinterpret_cast<uint8_t*>(self->pTable);
    if (table != nullptr) {
        uint32_t i = self->uiSize;
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_LooksMenuEvent(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(self->pTable);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
        return;
    }
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_LooksMenuEvent

// @f4 0x140cb7430  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Preset {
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

void BSTScatterTableKernel_NoOpFunctor_Preset(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_Preset(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_Preset(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_Preset

// @f4 0x140cb74f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Template_Entry {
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

void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Entry(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSCharacterTint_Template_Entry(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Entry(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Template_Entry

// @f4 0x140cb7740
namespace ns_BGSChargenUtils_UndoData_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Inner_BSTScatterTableBase_dtor_uint_float
{
public:
    ~Inner_BSTScatterTableBase_dtor_uint_float() throw();
    void* data[2];
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        BGSCharacterTint_Entries_Clear();
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    void BGSCharacterTint_Entries_Clear() throw();
};

class Owner
{
public:
    void BGSChargenUtils_UndoData_dtor();

    char pad00[0x28];
    LocalBSTArray<void*> kTintEntries;    // 0x28
    char pad40[0x48 - 0x40];
    Inner_BSTScatterTableBase_dtor_uint_float inner;          // 0x48
};

void Owner::BGSChargenUtils_UndoData_dtor()
{
    this->Owner::~Owner();
}
}   // namespace ns_BGSChargenUtils_UndoData_dtor

// @f4 0x140cb7a10  bscore/bstarrayalg.h:114
int BSContainer_ArrayElementDeleter_operator_call_BGSCharacterTint(void* owner, Interface* apThing)
{
    if (apThing != NULL)
    {
        apThing->unknown000(1);
    }
    return BSContainer::Continue;
}

// @f4 0x140cb7a40  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSTArray_Entry {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

// A heap-backed array whose allocator lives at offset 0 and element count at 0x10.
struct BSTArray_BGSCharacterTint_Template_Entry_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// src: reasoned name - clears the guarded array and registers the change.
int ClearAndNotifyGuardedArray(void*, BSTArray_BGSCharacterTint_Template_Entry_ptr* apThing)
{
    if (!apThing)
        return BSContainer::Continue;

    if (apThing->allocator.data) {
        apThing->allocator.Deallocate();
        apThing->iSize = 0;
    }

    BSTArrayBase_dtor(&apThing->iSize);
    BSTArrayHeapAllocator_dtor(apThing);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apThing, 0);

    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSTArray_Entry

// @f4 0x140cb7ae0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_Group {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_Group(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_Group

// @f4 0x140cb7b30
namespace ns_BSTArray_scalar_deleting_dtor_BGSCharacterTint {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_BGSCharacterTint_Template_Entry_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BGSCharacterTint(BSTArray_BGSCharacterTint_Template_Entry_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BGSCharacterTint

// @f4 0x140cb7bb0
namespace ns_BSTArray_scalar_deleting_dtor_Preset {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_dtor_Preset(void* apArg1, int apArg2)
{
    BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTArray_scalar_deleting_dtor_Preset

// @f4 0x140cb7c10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ChargenUtils {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ChargenUtils(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ChargenUtils

// @f4 0x140cb7c60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterMorph_Group {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterMorph_Group(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterMorph_Group

// @f4 0x140cb7cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Group {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Group(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Group

// @f4 0x140cb7d00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSChargenUtils {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSChargenUtils(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSChargenUtils

// @f4 0x140cb7d50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LooksMenuEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_LooksMenuEvent(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LooksMenuEvent

// @f4 0x140cb7da0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Preset {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_Preset(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Preset

// @f4 0x140cb7df0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Entry {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct BSTScatterTableEntry {
    void* Key;  // 00
    char pad08[8];
    void* pNext;     // 10

    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Entry(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Entry(uint32_t flags)
{
    pNext = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Template_Entry

// @f4 0x140cb7e50  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_NiTexture {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_NiTexture(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void AcquireReadCtrl() {
        uint32_t spins = 0;
        int32_t cur = Ctrl.v & 0x7FFFFFFF;
        long prev = Cas(&Ctrl.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = Ctrl.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&Ctrl.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void BSResource_REntryCache::WithReadLock(void* arID) {
    AcquireReadCtrl();
    BSResource_REntryCache_AcquireIfExistImpl_NiTexture(this, arID);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_NiTexture

// @f4 0x140cb7f00  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_NiTexture {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID NameID;                // 00
    volatile long Ctrl; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_NiTexture;

Entry** BSResource_REntryCache_Search_NiTexture(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_NiTexture(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_NiTexture(a_map, arID, &BSResource_REntryCache_deadbeef_NiTexture);
    if (slot) {
        Entry* pentry = *slot;
        if (pentry && pentry != &BSResource_REntryCache_deadbeef_NiTexture && pentry->NameID == *arID) {
            _InterlockedIncrement(&pentry->Ctrl);
            _mm_mfence();
            result = pentry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_NiTexture

// @f4 0x140cb7f80  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCounter;

	void Wait()
	{
		if (uiCounter < 10000)
		{
			++uiCounter;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_NiPointer(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	unsigned int oldCount = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(oldCount, oldCount + 1)) != oldCount)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			oldCount = apCtrl->iValue;
		}
		else
			oldCount = iOld;
		oldCount &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_NiTexture

// @f4 0x140cb8010  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils_2 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils_2(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSCharacterTint_Template_Entry_ChargenUtils_2

// @f4 0x140cb8070  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_ChargenUtils {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_ChargenUtils(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_ChargenUtils

// @f4 0x140cb80d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add_ChargenUtils {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add_ChargenUtils(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add_ChargenUtils

// @f4 0x140cb8130  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_NiTexture {
void** BSTObjectArena_Reserve_NiTexture(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_NiTexture(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_NiTexture(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiTexture

// @f4 0x140cb81a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_ChargenUtils {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_ChargenUtils

// @f4 0x140cb81e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_AddUninitialized_ChargenUtils {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterMorph_Group;

// A BSTArray of BGSCharacterMorph::Group pointers: the heap block followed by the element count.
struct BGSCharacterMorphGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_AddUninitialized(BGSCharacterMorphGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_AddUninitialized_ChargenUtils

// @f4 0x140cb8220  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_ChargenUtils_2 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Entry;

// A BSTArray of BGSCharacterTint::Template::Entry pointers: the heap block followed by the element count.
struct BGSCharacterTintEntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Entry(BGSCharacterTintEntryArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_ChargenUtils_2

// @f4 0x140cb8260  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Group_ChargenUtils {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Group;

// A BSTArray of BGSCharacterTint::Template::Group pointers: the heap block followed by the element count.
struct BGSCharacterTintGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Group(BGSCharacterTintGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Group_ChargenUtils

// @f4 0x140cb82a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_float {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_float(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_float

// @f4 0x140cb82f0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCharacterMorph_Group(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}

// @f4 0x140cb8340  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Group {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Group(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Group

// @f4 0x140cb8390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSChargenUtils {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSChargenUtils(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSChargenUtils

// @f4 0x140cb83e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_LooksMenuEvent {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_LooksMenuEvent(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_LooksMenuEvent

// @f4 0x140cb8430  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Preset {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Preset(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Preset

// @f4 0x140cb8480  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Entry {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Entry(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCharacterTint_Template_Entry

// @f4 0x140cb84d0  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_NiTexture(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x140cb8580  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSCharacterTint_Template {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSCharacterTint_Template

// @f4 0x140cb85b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ChargenCharacterUpdateEvent {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkChargenCharacterUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ChargenCharacterUpdateEvent

// @f4 0x140cb85e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Clear_ChargenUtils {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Clear(BSTArrayOfPointers* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Clear_ChargenUtils

// @f4 0x140cb8610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Clear_ChargenUtils {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfIdPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Clear(BSTArrayOfIdPointers* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Clear_ChargenUtils

// @f4 0x140cb8640  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Clear_ChargenUtils {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfFormPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Clear(BSTArrayOfFormPointers* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Clear_ChargenUtils

// @f4 0x140cb86b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_NiTexture {
// One block of the arena: 128 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    void* cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    void** pCurrAddPos;        // 28
    void** pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next, bool release)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->pNext = arena->pAvail;
        arena->pAvail = arena->pHead;
    }
    arena->pHead = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_NiTexture(BSTObjectArena* arena, bool abFreeMemory)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 128) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next, abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
    while (arena->pAvail) {
        BSTObjectArena_Page* pnext = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = pnext;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_NiTexture

// @f4 0x140cb8800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiTexture {
// BSTObjectArena_ClearFront_NiTexture: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena
{
    void BSTObjectArena_ClearFront_NiTexture(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* pHead;
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* pool, SlotBlock* block);

void BSTObjectArena::BSTObjectArena_ClearFront_NiTexture(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->slots + 128)
    {
        SlotBlock* next = pHead->next;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->next = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiTexture

// @f4 0x140cb8910  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSChargenUtils {
struct AxisRemappingData { int AxisMap[6]; };   // the members used here
struct BSTScatterTableEntry   // the members used here
{
    unsigned int Key;   // 0x00
    AxisRemappingData Value;   // 0x04
    char pad1c[0x4];
    BSTScatterTableEntry* pNext;   // 0x20
};

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_BGSChargenUtils(BSTScatterTableEntry* apEntry, char* apNext, char* aKey, AxisRemappingData* aValue)
{
    if (apEntry != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(aKey);
        apEntry->Key = value1;
        uint32_t value2 = aValue->AxisMap[0];
        apEntry->Value.AxisMap[0] = value2;
        uint32_t value3 = aValue->AxisMap[1];
        apEntry->Value.AxisMap[1] = value3;
        uint32_t value4 = aValue->AxisMap[2];
        apEntry->Value.AxisMap[2] = value4;
        uint32_t value5 = aValue->AxisMap[3];
        apEntry->Value.AxisMap[3] = value5;
        uint32_t value6 = aValue->AxisMap[4];
        apEntry->Value.AxisMap[4] = value6;
        uint32_t value7 = aValue->AxisMap[5];
        apEntry->pNext = reinterpret_cast<BSTScatterTableEntry*>(apNext);
        apEntry->Value.AxisMap[5] = value7;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSChargenUtils

// @f4 0x140cb8950  bscore/BSTScatterTable.h:209
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_LooksMenuEvent(char* apEntry, char* apNext, char* aKey, char* aValue)
{
    if (apEntry != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(aKey);
        *reinterpret_cast<uint32_t*>(apEntry) = value1;
        uint32_t value2 = *reinterpret_cast<uint32_t*>(aValue);
        *reinterpret_cast<char**>((apEntry + 0x8)) = apNext;
        *reinterpret_cast<uint32_t*>((apEntry + 0x4)) = value2;
    }
}

// @f4 0x140cb8970  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_Preset(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        void* ptr = *(void**)aKey;
        *(void**)apEntry = ptr;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x140cb8990  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_Template(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        void* ptr = *(void**)aKey;
        *(void**)apEntry = ptr;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x140cb89b0  shared/tesforms/character/TESNPC.h:685
namespace ns_TESNPC_CopyMorphSlidersTo {
// Clears the live entries of a slot array and resets its counters, then lets the owner's tracker know.
struct SlotEntry {
    uint32_t unk00;
    uint32_t key;
    void* held;
};

struct BSTHashMap_unsigned_int_float_BSTDefaultScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk20;
    SlotEntry* pTable;
};

class TESFileArray;
class BGSTransform;
class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
class TESPackage;
class DestructibleObjectData;
class TESObjectARMO;
class BGSAttackDataMap;
class PerkRankData;
class TESRace;
class BGSListForm;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class TESCombatStyle;
class CreatureSounds;
class TESFurniture;
class BGSOutfit;
class TESFaction;
struct TESNPC {
    void* unk000;
    TESFileArray* SourceFiles;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* ObjectTemplate_ItemA_pBuffer;
    void* unk040;
    void* unk048;
    void* unk050;
    BGSTransform* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    void* ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    void* FactionsA_pBuffer;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* pContainerObjectsA;
    void* unk0E0;
    void* unk0E8;
    void* pSpellData;
    void* unk0F8;
    void* unk100;
    void* unk108;
    TESPackage* AIPackList_listPackages_m_item;
    void* AIPackList_listPackages_m_pkNext;
    void* unk120;
    void* strFullName;
    void* unk130;
    void* unk138;
    DestructibleObjectData* pData;
    void* unk148;
    TESObjectARMO* pFormSkin;
    void* unk158;
    void* unk160;
    void* pKeywordsA;
    void* unk170;
    void* unk178;
    BGSAttackDataMap* spAttackDataMap;
    void* unk188;
    PerkRankData* pPerksA;
    void* unk198;
    void* unk1A0;
    void* pProperties;
    void* unk1B0;
    TESRace* pFormRace;
    void* unk1C0;
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
    void* unk1F8;
    BGSLocationRefType* pForcedType;
    void* unk208;
    BGSTerminal* pTerminal;
    void* unk218;
    void* unk220;
    void* AttachParents_pArray;
    void* unk230;
    void* data;
    TESClass* pCl;
    void* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    void* unk260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    void* unk278;
    void* unk280;
    void* unk288;
    CreatureSounds* pSoundCreature;
    void* ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    void* pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    void* unk2E8;
    void* pRelationshipA;
    void* pMorphSliderValues;
    void CopyMorphSlidersTo(BSTHashMap_unsigned_int_float_BSTDefaultScatterTable* array) const;
};

void BSTScatterTableKernel_NoOpFunctor_uint_float(SlotEntry* entry, uint32_t* key);
void BSTHashMapBase_CopyTo_float(void* tracker, BSTHashMap_unsigned_int_float_BSTDefaultScatterTable* array);

void TESNPC::CopyMorphSlidersTo(BSTHashMap_unsigned_int_float_BSTDefaultScatterTable* arCopyTo) const
{
    SlotEntry* e = arCopyTo->pTable;
    if (e) {
        for (uint32_t n = arCopyTo->uiSize; n-- != 0;) {
            if (e->held) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(e, &e->key);
                e->held = 0;
            }
            ++e;
        }
    } else {
        arCopyTo->uiSize = 0;
    }
    arCopyTo->uiFree = arCopyTo->uiSize;
    arCopyTo->uiLastFree = arCopyTo->uiSize;
    if (pMorphSliderValues) {
        BSTHashMapBase_CopyTo_float(pMorphSliderValues, arCopyTo);
    }
}
}   // namespace ns_TESNPC_CopyMorphSlidersTo

// @f4 0x140cb8a50  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB {
struct BSResource_Entry {
    uint8_t field_00[0x18];
    void* pNext;
    void* Data;
    uint32_t UserFlags;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource_Entry* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
BSResource_Entry* BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSResource_Entry* object = static_cast<BSResource_Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSResource_Entry), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->pNext = 0;
        object->Data = 0;
        object->UserFlags = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB

// @f4 0x140cb8ad0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_float

// @f4 0x140cb8b10  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterMorph_Group {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCharacterMorph_Group(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterMorph_Group

// @f4 0x140cb8b50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Group {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Group(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Group

// @f4 0x140cb8b90  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSChargenUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSChargenUtils(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSChargenUtils

// @f4 0x140cb8bd0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_LooksMenuEvent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_LooksMenuEvent(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_LooksMenuEvent

// @f4 0x140cb8c10  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Preset(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x140cb8c50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Entry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Entry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSCharacterTint_Template_Entry

// @f4 0x140cb8e00  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSChargenUtils {
// BSTHashMapBase_GetAt_BGSChargenUtils: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_ChargenUtils(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_BGSChargenUtils(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_BGSChargenUtils(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_ChargenUtils(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSChargenUtils

// @f4 0x140cb8ea0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_float {
struct BSTScatterTableEntry_BSFixedString_ptr_float {
    void** Key;
    void* value;
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSFixedString_ptr_float* pTerminator;
};

BSTScatterTableEntry_BSFixedString_ptr_float* BSTScatterTableKernel_GetAt_BSFixedString_float(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_ptr_float* apTable, uint32_t aHashValue, BSFixedString* aKey)
{
    BSTScatterTableEntry_BSFixedString_ptr_float* presult = 0;
    if (apTable != 0) {
        BSTScatterTableEntry_BSFixedString_ptr_float* pentry = &apTable[(table->uiSize - 1) & aHashValue];
        if (pentry != 0 && pentry->pNext != 0) {
            void* wanted = aKey->pData;
            do {
                if (*pentry->Key == wanted) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != 0 && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_float

// @f4 0x140cb8f00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_3 {
// One entry of the hash map: key, value, chain link.
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr {
    uint32_t Key;            // 00
    void* Value;             // 08
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct BSTScatterTableKernel {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pTerminator;   // 10 (end of chain)

    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_3(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_3(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* presult = NULL;
    if (apTable != NULL)
    {
        BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_3

// @f4 0x140cb8f60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils_2 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils_2(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils_2(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Template_ChargenUtils_2

// @f4 0x140cb8fc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_ChargenUtils_2 {
struct BSTScatterTableKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    void* pTerminator;
};

struct BSTScatterTableEntry
{
    uint32_t Key;
    uint8_t unknown004[0x1c];
    void* pNext;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetAt_ChargenUtils_2(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t aHashValue, uint32_t* aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable != NULL)
    {
        uint32_t index = (table->uiSize - 1) & aHashValue;
        BSTScatterTableEntry* pentry = &apTable[index];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            uint32_t target = *aKey;
            do
            {
                if (pentry->Key == target)
                {
                    presult = pentry;
                    break;
                }
                pentry = (BSTScatterTableEntry*)pentry->pNext;
            }
            while (pentry != NULL && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ChargenUtils_2

// @f4 0x140cb9070  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_4 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_4

// @f4 0x140cb90d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2

// @f4 0x140cb9180  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float {
struct BSTScatterTableEntry_BSFixedString_ptr_float {
    BSFixedString* Key;
    float Value;
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;
};

struct ScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    BSTScatterTableEntry_BSFixedString_ptr_float* sentinel;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_BSFixedString_ptr_float* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

template <typename Traits>
class BSTScatterTableBase {
public:
    bool GetAtImpl(BSFixedString const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140cb9180
bool BSTScatterTableBase<int>::GetAtImpl(BSFixedString const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey.pData, 0);

    BSTScatterTableEntry_BSFixedString_ptr_float* result = 0;
    BSTScatterTableEntry_BSFixedString_ptr_float* entries = ((ScatterTable*)this)->entries;
    if (entries) {
        BSTScatterTableEntry_BSFixedString_ptr_float* entry = &entries[hash & (((ScatterTable*)this)->capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key->pData == aKey.pData) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != ((ScatterTable*)this)->sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float

// @f4 0x140cb9220  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterMorph_Group {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BGSCharacterMorph_Group(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterMorph_Group

// @f4 0x140cb92b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Group {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Group(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Group

// @f4 0x140cb9340  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSChargenUtils {
// BSTScatterTableBase_GetAtImpl_BGSChargenUtils: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_ChargenUtils(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BGSChargenUtils(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BGSChargenUtils(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_ChargenUtils(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSChargenUtils

// @f4 0x140cb9390  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_LooksMenuEvent {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_LooksMenuEvent(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_LooksMenuEvent

// @f4 0x140cb9420  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Preset {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_Preset(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry *found = 0;
    BSTScatterTableEntry *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Preset

// @f4 0x140cb94c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Entry {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Entry(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Template_Entry

// @f4 0x140cb9560  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_HeadPartType {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_HeadPartType(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_HeadPartType

// @f4 0x140cb9630  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BSTextureDB {
struct BSTSmartPointer {
    void* pPtr;
};

struct BSResource_EntryDBBase {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_NiTexture();
extern void* BSResource_REntryCache_AcquireIfExist_NiTexture(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(BSTSmartPointer* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_bca97883(char* table, void* key, BSTSmartPointer** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BSTextureDB(BSResource_EntryDBBase* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* pentry;
    if (abCreateIfNotExist) {
        pentry = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_NiTexture);
    } else {
        pentry = BSResource_REntryCache_AcquireIfExist_NiTexture(&owner->table, arNameID);
        if (!pentry) {
            BSTSmartPointer handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.pPtr, arNameID)) {
                BSTSmartPointer* createStream = &handle;
                pentry = BSResource_REntryCache_Acquire_lambda_bca97883(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.pPtr);
        }
    }
    *output = pentry;
    return pentry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSTextureDB

// @f4 0x140cb9700  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_float {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_float(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BSFixedString_float(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_float

// @f4 0x140cb9760  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group {
// BSTScatterTableEntry<uint, BGSCharacterMorph::Group*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterMorph::Group*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BGSCharacterMorph_Group_ptr* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group

// @f4 0x140cb97c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group {
// BSTScatterTableEntry<uint, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group

// @f4 0x140cb9820  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSChargenUtils {
class BSTScatterTableKernel
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* pNext;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(Entry* entries);

    unsigned char unknown000[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
};

BSTScatterTableKernel::Entry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(Entry* apTable)
{
    Entry* presult = 0;
    if (uiFree != 0)
    {
        uint32_t mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            Entry* pentry = &apTable[uiLastFree];
            if (pentry->pNext == 0)
                presult = pentry;
        } while (presult == 0);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSChargenUtils

// @f4 0x140cb9880  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_LooksMenuEvent {
struct BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* BSTScatterTableKernel_GetNewEntry_LooksMenuEvent(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* apTable)
{
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_LooksMenuEvent

// @f4 0x140cb98d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Preset {
// BSTScatterTableEntry<BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BGSCharacterMorph::Group* and values BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Preset

// @f4 0x140cb9930  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry {
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>* and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry

// @f4 0x140cb99b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_ChargenUtils {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_ChargenUtils(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSFixedString_Hash_ChargenUtils

// @f4 0x140cb99d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSCharacterMorph_Group_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSCharacterMorph_Group_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSCharacterMorph_Group_Hash

// @f4 0x140cb99f0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSTArray {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct BSCStringHashPolicy {
    uint32_t operator()(const char* const& key) const;
};

// src: reasoned name (hashes a string key for a scatter table)
uint32_t BSCStringHashPolicy::operator()(const char* const& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSTArray

// @f4 0x140cb9c60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140cb9d90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_float {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_float

// @f4 0x140cb9da0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterMorph_Group {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCharacterMorph_Group()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterMorph_Group

// @f4 0x140cb9db0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Group {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Group()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Group

// @f4 0x140cb9dc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSChargenUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSChargenUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSChargenUtils

// @f4 0x140cb9dd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_LooksMenuEvent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_LooksMenuEvent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_LooksMenuEvent

// @f4 0x140cb9de0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Preset {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Preset()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Preset

// @f4 0x140cb9df0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Entry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Entry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Template_Entry

// @f4 0x140cb9e00  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_NiTexture {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_NiTexture()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_NiTexture

// @f4 0x140cb9e10  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NiTexture(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x140cb9e20  bscore/BSTObjectArena.h:68
// Object holding a second part at offset 0x400.
struct LargeObject
{
    uint8_t pad000[0x400];
    uint8_t tail[1];  // 0x400

    uint8_t* BSTObjectArena_PageEndT_NiTexture();
};

// Returns the part that starts at offset 0x400.
uint8_t* LargeObject::BSTObjectArena_PageEndT_NiTexture()
{
    return tail;
}

// @f4 0x140cb9e30  shared/tesforms/character/BGSCharacterMorph.h:198
struct GetterTarget
{
    float DefaultTransform_kPosition_x;
    float DefaultTransform_kPosition_y;
    float DefaultTransform_kPosition_z;
    float DefaultTransform_kRotation_x;
    float DefaultTransform_kRotation_y;
    float DefaultTransform_kRotation_z;
    float DefaultTransform_kScale_x;
    float DefaultTransform_kScale_y;
    float DefaultTransform_kScale_z;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int AssociatedTintSlot;
    int eAssociatedHeadPartType;
};

// Reads the 32-bit value at offset 0x3c.
int BGSCharacterMorph_FacialBoneRegion_QAssociatedHeadPartType(const GetterTarget* object)
{
    return object->eAssociatedHeadPartType;
}

// @f4 0x140cb9e40  shared/tesforms/character/BGSCharacterMorph.h:192
struct Stand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Name;
    uint64_t cAssociatedMorphGroupName;

    uint64_t* BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphGroupName();
};

// Returns the address of the member at +0x30.
uint64_t* Stand::BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphGroupName()
{
    return &cAssociatedMorphGroupName;
}

// @f4 0x140cb9e50  shared/tesforms/character/BGSCharacterMorph.h:209
namespace ns_BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphSliders {
struct FacialBoneRegion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Name;
    uint64_t cAssociatedMorphGroupName;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t BoneMinMaxMap_pTerminator;
    uint64_t unk60;
    uint64_t BoneMinMaxMap_pTable;
    uint8_t unk70;
    void* QAssociatedMorphSliders();
};

void* FacialBoneRegion::QAssociatedMorphSliders() {
    return &unk70;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphSliders

// @f4 0x140cb9e60  shared/tesforms/character/BGSCharacterMorph.h:195
namespace ns_BGSCharacterMorph_FacialBoneRegion_QAssociatedTintSlot {
struct FacialBoneRegion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Name;
    uint64_t cAssociatedMorphGroupName;
    unsigned char AssociatedTintSlot[0x4];
    void* QAssociatedTintSlot();
};

void* FacialBoneRegion::QAssociatedTintSlot() {
    return AssociatedTintSlot;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_QAssociatedTintSlot

// @f4 0x140cb9e70  shared/tesforms/character/TESRace.h:606
struct TESRace_QAvailableHairColors_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1];
};

struct TESRace_QAvailableHairColors_Data {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void* TESRace_QAvailableHairColors(TESRace_QAvailableHairColors_Struct* self, int32_t index)
{
    void** array = self->unk698;
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        TESRace_QAvailableHairColors_Data* data = (TESRace_QAvailableHairColors_Data*)ptr;
        return data->unk20;
    }

    return nullptr;
}

// @f4 0x140cb9e90  shared/tesforms/character/TESRace.h:608
namespace ns_TESRace_QAvailableHeadPresets {
// Per-sex face data attached to a race; pPresetNPCsA holds the chargen head presets. // src: PDB 1.10.155
struct FaceRelatedData // src: PDB 1.10.155
{
    void* pTintingTemplate;
    void* pFaceDetailsTextureSetsA;
    void* pDefaultFaceDetailsTextureSet;
    FaceRelatedData* pPresetNPCsA; // 0x18
};

struct TESRace // src: PDB 1.10.155
{
    char unk000[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // 0x698
};

// TESRace::QAvailableHeadPresets -- returns the head preset list for a sex. // src: PDB 1.10.155
FaceRelatedData* __fastcall TESRace_QAvailableHeadPresets(const TESRace* thisPtr, int aeSex)
{
    FaceRelatedData* result = thisPtr->pFaceRelatedData[aeSex];
    if (result != nullptr)
        return result->pPresetNPCsA;
    return result;
}
}   // namespace ns_TESRace_QAvailableHeadPresets

// @f4 0x140cb9eb0  shared/tesforms/character/BGSHeadPart.h:134
namespace ns_BGSHeadPart_QChargenConditions {
    struct BGSHeadPart { char m_pad[1];
    BGSHeadPart* QChargenConditions();
};
BGSHeadPart* BGSHeadPart::QChargenConditions() { return (BGSHeadPart*)(this + 0x168); }
}   // namespace ns_BGSHeadPart_QChargenConditions

// @f4 0x140cb9ec0  shared/tesforms/character/BGSCharacterTint.h:441
namespace ns_BGSCharacterTint_Template_Group_QChargenIndex {
// The object this getter reads.
struct Group {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t ID;  // +0x08
    int32_t ChargenIndex;  // +0x0c
    int32_t QChargenIndex();
};

int32_t Group::QChargenIndex()
{
    return ChargenIndex;
}
}   // namespace ns_BGSCharacterTint_Template_Group_QChargenIndex

// @f4 0x140cb9ed0  game/misc/ChargenUtils.h:142
// The record the owner below points to at +0x90; a 32-bit value at +0x10.
struct LinkedRecord
{
	void* pBuffer;
	void* unk08;
	unsigned int iSize;  // 10
};

// An object pointing to a record at +0x90 (its earlier fields are not known here).
struct RecordHolder
{
	void* unk00;
	void* pSinksA_pBuffer;
	void* unk10;
	void* unk18;
	void* pPendingRegistersA_pBuffer;
	void* unk28;
	void* unk30;
	void* pPendingUnregistersA_pBuffer;
	void* unk40;
	void* unk48;
	void* unk50;
	void* rTargetActor;
	void* pTargetNPC;
	void* pCacheNPC;
	void* pCharacterPresetsA;
	void* HairColorsA_pBuffer;
	void* unk80;
	void* unk88;
	LinkedRecord* pComplexionsA;  // 90

	unsigned int BGSChargenUtils_QComplexionCount() const;
};

// The 32-bit value at +0x10 of the linked record.
unsigned int RecordHolder::BGSChargenUtils_QComplexionCount() const
{
	return pComplexionsA->iSize;
}

// @f4 0x140cb9ee0  shared/tesforms/gameplay/BGSColorForm.h:60
namespace ns_BGSColorForm_QConditions {
struct BGSColorForm {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    void* Conditions;
    void* QConditions();
};

void* BGSColorForm::QConditions() {
    return &Conditions;
}
}   // namespace ns_BGSColorForm_QConditions

// @f4 0x140cb9ef0  shared/tesforms/character/BGSCharacterTint.h:354
// Stand-in for the block this accessor reads a counter from.
struct CounterBlock
{
    void *unk00;
    void *Name;
    void *ChargenConditions;
    void *unk18;
    void *cMaskTextureName;
    int uiDefaultIndex;
};

int BGSCharacterTint_Template_Palette_QDefaultIndex(CounterBlock *self)
{
    return self->uiDefaultIndex;
}

// @f4 0x140cb9f00  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_NiTexture {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_NiTexture();

    void* pScrapHeap;
    uint8_t pad8[0x30];
    uint32_t Size;
};

bool NiAVObject::BSTObjectArena_QEmpty_NiTexture()
{
    return Size == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_NiTexture

// @f4 0x140cb9f10  shared/tesforms/character/BGSCharacterTint.h:446
// src: PDB 1.10.155 name BGSCharacterTint::Template::Group::QEntryCount.
struct ObjectWithValue20 {
  void *Name;
  void *unk08;
  void *EntriesA_pBuffer;
  void *unk18;
  uint32_t EntriesA_iSize;
};

// description (ours): reads the 32-bit value at offset 0x20.
uint32_t BGSCharacterTint_Template_Group_QEntryCount(const ObjectWithValue20 *object) {
  return object->EntriesA_iSize;
}

// @f4 0x140cb9f20  shared/tesforms/character/TESRace.h:970
namespace ns_TESRace_QFaceDetailsTextureSets {
// TESRace::FaceRelatedData  // src: PDB 1.10.155
struct FaceRelatedData
{
    void* pTintingTemplate;
    void* pFaceDetailsTextureSetsA; // src: PDB 1.10.155
};

// TESRace  // src: PDB 1.10.155
struct TESRace
{
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // src: PDB 1.10.155
    FaceRelatedData* QFaceDetailsTextureSets(int aeSex);
};

// TESRace::QFaceDetailsTextureSets  // src: PDB 1.10.155
FaceRelatedData* TESRace::QFaceDetailsTextureSets(int aeSex)
{
    FaceRelatedData* result = pFaceRelatedData[aeSex];
    if (result != nullptr)
        return (FaceRelatedData*)result->pFaceDetailsTextureSetsA;
    return result;
}
}   // namespace ns_TESRace_QFaceDetailsTextureSets

// @f4 0x140cb9f40  shared/tesforms/character/BGSCharacterTint.h:247
// An object with a flag byte at +0x1E (its earlier fields are not known here).
struct FlaggedObject
{
	void* unk00;
	void* Name;
	void* ChargenConditions;
	int eSlot;
	short unk1C;
	unsigned char cFlags;  // 1E

	bool BGSCharacterTint_Template_Entry_QIsChargenDetail() const;
};

// Tests flag bit 1.
bool FlaggedObject::BGSCharacterTint_Template_Entry_QIsChargenDetail() const
{
	return (cFlags & 2) > 0;
}

// @f4 0x140cb9f50  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_QKey {
struct BSTScatterTableDefaultKVStorage_BSFixedString_ptr_float
{
    void* Key;
};

// Returns the pointer stored in the object's first slot.
void* BSTScatterTableDefaultKVStorage_BSFixedString_float_QKey(BSTScatterTableDefaultKVStorage_BSFixedString_ptr_float* object)
{
    return object->Key;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_QKey

// @f4 0x140cb9f60  bscore/BSTScatterTable.h:1615
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BGSCharacterMorph_Group(void* object)
{
    return object;
}

// @f4 0x140cb9f70  bscore/BSTScatterTable.h:1615
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BGSCharacterTint_Template_Group(void* object)
{
    return object;
}

// @f4 0x140cb9f80  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void *BSTScatterTableDefaultKVStorage_QKey_BGSChargenUtils(void *value)
{
    return value;
}

// @f4 0x140cb9f90  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_LooksMenuEvent(void* value)
{
    return value;
}

// @f4 0x140cb9fa0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_Preset(void* value)
{
    return value;
}

// @f4 0x140cb9fb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_BGSCharacterTint_Template_Entry(void* value)
{
    return value;
}

// @f4 0x140cb9fc0  bscore/BSTScatterTable.h:77
__int64 BSTScatterTableEntry_QKey_BSFixedString_float(const __int64* value)
{
    return *value;
}

// @f4 0x140cb9fd0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSCharacterMorph_Group(void* value)
{
    return value;
}

// @f4 0x140cb9fe0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_uint_BGSCharacterTint_Template_Group(void* value)
{
    return value;
}

// @f4 0x140cb9ff0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSChargenUtils(void* value)
{
    return value;
}

// @f4 0x140cba000  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_LooksMenuEvent(void* value)
{
    return value;
}

// @f4 0x140cba010  bscore/BSTScatterTable.h:77
// src: PDB 1.10.155 name BSTScatterTableEntry::QKey; description (ours): (returns the object it is called on)
void* BSTScatterTableEntry_Group_ptr_BSTArray_ptr_Preset_QKey(void* object)
{
    return object;
}

// @f4 0x140cba020  bscore/BSTScatterTable.h:77
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_BGSCharacterTint_Template_Entry_Group(void* object)
{
    return object;
}

// @f4 0x140cba030  shared/tesforms/character/BGSCharacterTint.h:239
namespace ns_BGSCharacterTint_Template_Entry_QName {
struct Entry;

struct Entry
{
    uint8_t pad0[0x8];
    void* Name; // +0x8
    void QName();
};

void BGSLocalizedString_QString(void*);

void Entry::QName()
{
    BGSLocalizedString_QString(&Name);
}
}   // namespace ns_BGSCharacterTint_Template_Entry_QName

// @f4 0x140cba040  shared/tesforms/character/BGSCharacterTint.h:436
namespace ns_BGSCharacterTint_Template_Group_QName {
void BGSLocalizedString_QString();

void BGSCharacterTint_Template_Group_QName(void)
{
    BGSLocalizedString_QString();
    return;
}
}   // namespace ns_BGSCharacterTint_Template_Group_QName

// @f4 0x140cba050  shared/tesforms/gameplay/BGSColorForm.h:54
namespace ns_BGSColorForm_QPlayable {
// BGSColorForm_QPlayable: the lowest bit of the flags at +0x40.
// src: reasoned (name unknown)
struct BGSColorForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t Conditions;  // 38
    uint32_t uiFlags;  // 40

    uint32_t BGSColorForm_QPlayable();
};

uint32_t BGSColorForm::BGSColorForm_QPlayable()
{
    return uiFlags & 1;
}
}   // namespace ns_BGSColorForm_QPlayable

// @f4 0x140cba060  shared/tesforms/character/BGSCharacterMorph.h:64
// src: PDB 1.10.155 name BGSCharacterMorph::Preset::QPlayable; description (ours): returns the field with the observed unsigned shift or mask applied.
uint32_t BGSCharacterMorph_Preset_QPlayable(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[24]) & 0x1;
}

// @f4 0x140cba070  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSResource {
struct BSTObjectArena
{
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    int Size;
};

// Returns the 32-bit value stored at offset 0x38.
int BSTObjectArena_QSize_BSResource(BSTObjectArena* object)
{
    return object->Size;
}
}   // namespace ns_BSTObjectArena_QSize_BSResource

// @f4 0x140cba080  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_float {
extern char BSTScatterTableKernel_deadbeef_BSFixedString_float;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_float() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSFixedString_float() const
{
    return &BSTScatterTableKernel_deadbeef_BSFixedString_float;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedString_float

// @f4 0x140cba090  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterMorph_Group {
extern int BSTScatterTableKernel_deadbeef_BGSCharacterMorph_Group;

// Returns the address of a global; what it holds is not known yet.
int* BSTScatterTableKernel_QTerminatorAddr_BGSCharacterMorph_Group()
{
    return &BSTScatterTableKernel_deadbeef_BGSCharacterMorph_Group;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterMorph_Group

// @f4 0x140cba0a0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Group {
extern char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Group;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Group() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Group() const
{
    return &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Group;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Group

// @f4 0x140cba0b0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSChargenUtils {
extern char BSTScatterTableKernel_deadbeef_BGSChargenUtils;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSChargenUtils() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSChargenUtils() const
{
    return &BSTScatterTableKernel_deadbeef_BGSChargenUtils;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSChargenUtils

// @f4 0x140cba0c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_LooksMenuEvent {
extern char BSTScatterTableKernel_deadbeef_LooksMenuEvent;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_LooksMenuEvent() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_LooksMenuEvent() const
{
    return &BSTScatterTableKernel_deadbeef_LooksMenuEvent;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_LooksMenuEvent

// @f4 0x140cba0d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Preset {
extern char BSTScatterTableKernel_deadbeef_Preset;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Preset() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Preset() const
{
    return &BSTScatterTableKernel_deadbeef_Preset;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Preset

// @f4 0x140cba0e0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Entry {
extern char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Entry;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Entry() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Entry() const
{
    return &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Entry;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Template_Entry

// @f4 0x140cba0f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_QValue {
struct UnkObject {
    uint64_t Key;
    float Value;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_float_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_QValue

// @f4 0x140cba100  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterMorph_Group {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCharacterMorph_Group(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterMorph_Group

// @f4 0x140cba110  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Group {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Group(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Group

// @f4 0x140cba120  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSChargenUtils {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x18];
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSChargenUtils(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSChargenUtils

// @f4 0x140cba130  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_LooksMenuEvent {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x4];
};

void* BSTScatterTableDefaultKVStorage_QValue_LooksMenuEvent(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_LooksMenuEvent

// @f4 0x140cba140  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Preset {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_Preset(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Preset

// @f4 0x140cba150  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Entry {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Entry(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Template_Entry

// @f4 0x140cba160  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_float {
struct UnkObject {
    uint64_t Key;
    float Value;
};

void* BSTScatterTableEntry_QValue_BSFixedString_float(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_float

// @f4 0x140cba170  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCharacterMorph_Group {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BGSCharacterMorph_Group(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCharacterMorph_Group

// @f4 0x140cba180  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Group {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Group(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Group

// @f4 0x140cba190  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSChargenUtils {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x18];
};

void* BSTScatterTableEntry_QValue_BGSChargenUtils(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSChargenUtils

// @f4 0x140cba1a0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_LooksMenuEvent {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x4];
};

void* BSTScatterTableEntry_QValue_LooksMenuEvent(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_LooksMenuEvent

// @f4 0x140cba1b0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Preset {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_Preset(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Preset

// @f4 0x140cba1c0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Entry {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Entry(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Template_Entry

// @f4 0x140cba1d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_float {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry_BSFixedString_ptr_float
{
    unsigned __int64* Key;
    void* value[1];
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSFixedString_float
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_BSFixedString_ptr_float* entries;
};

void BSTScatterTableKernel_SetAt_BSFixedString_float_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSFixedString_float* table, BSTScatterTableEntry_BSFixedString_ptr_float* entries, unsigned int hash, BSTScatterTableEntry_BSFixedString_ptr_float* source);

void BSTScatterTableBase_Rehash_BSFixedString_float(Table_BSTScatterTableBase_Rehash_BSFixedString_float* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_BSFixedString_ptr_float* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_BSFixedString_ptr_float* entries = (BSTScatterTableEntry_BSFixedString_ptr_float*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_BSFixedString_ptr_float), 0, false);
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
        BSTScatterTableEntry_BSFixedString_ptr_float* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, *pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_float_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_float

// @f4 0x140cba2f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCharacterMorph_Group {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSCharacterMorph_Group();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSCharacterMorph_Group() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCharacterMorph_Group

// @f4 0x140cba400  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group

// @f4 0x140cba510  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSChargenUtils {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* value[3];
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BGSChargenUtils
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSChargenUtils* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_BGSChargenUtils(Table_BSTScatterTableBase_Rehash_BGSChargenUtils* table)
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
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSChargenUtils

// @f4 0x140cba620  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_LooksMenuEvent {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType
{
    unsigned int Key;
    unsigned int pad04;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pNext;
};

struct Table_BSTScatterTableBase_Rehash_LooksMenuEvent
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entries;
};

void BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_LooksMenuEvent* table, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* source);

void BSTScatterTableBase_Rehash_LooksMenuEvent(Table_BSTScatterTableBase_Rehash_LooksMenuEvent* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* entries = (BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType), 0, false);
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
        BSTScatterTableEntry_unsigned_int_LooksMenuEvent_EventType* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_LooksMenuEvent

// @f4 0x140cba730  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Preset {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_Preset();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_Preset() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Preset

// @f4 0x140cba840  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry

// @f4 0x140cba960  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiTexture {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x8];
    Entry* pHead;
    Entry** ppTail;
    Entry* pCurr;
    Entry* pAvail;
    Entry* pCurrAddPos;
    Entry* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_NiTexture(BSTObjectArena* list, bool abFreeMemory)
{
    Entry** headLink = &list->pHead;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->pCurr)
    {
        list->ppTail = headLink;
        list->pCurrAddPos = NULL;
        list->pCurrHeadPos = NULL;
        list->pCurr = NULL;
    }
    else
    {
        list->pCurrHeadPos = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->pAvail;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiTexture

// @f4 0x140cba9e0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_NiTexture {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_NiTexture(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_NiTexture;

struct Entry {
    uint32_t NameID_uiFile;
};

struct BSResource_REntryCache {
    uint64_t f00;
    Entry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;

    void RehashClearTombstones();
};

struct Page {
    Entry* cBuffer[128];
    Page* pNext;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->cBuffer + 128) {
            page = page->pNext;
            if (page) {
                cur = page->cBuffer;
            }
        }
    }
};

struct Alloc {
    uint64_t pScrapHeap;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct BSTObjectArena {
    Alloc alloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Entry** pCurrAddPos;
    Entry** pCurrHeadPos;
    uint32_t Size;

    BSTObjectArena()
        : alloc()
        , pHead(NULL)
        , ppTail(&pHead)
        , pCurr(NULL)
        , pAvail(NULL)
        , pCurrAddPos(NULL)
        , pCurrHeadPos(NULL)
        , Size(0) {
    }

    ~BSTObjectArena() {
        BSTObjectArena_dtor_NiTexture(this);
    }

    Entry** AllocSlot() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + 128) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->pNext = NULL;
                *ppTail = page;
                ppTail = &page->pNext;
                pCurr = page;
            } else {
                pCurr = NULL;
            }
            if (!pCurrHeadPos) {
                pCurrHeadPos = (Entry**)pCurr;
            }
            pCurrAddPos = pCurr->cBuffer;
        }
        ++Size;
        return pCurrAddPos++;
    }

    Entry** EndPtr() const {
        Entry** e = pCurrAddPos;
        if (pCurr && e >= pCurr->cBuffer + 128 && pCurr->pNext) {
            e = pCurr->pNext->cBuffer;
        }
        return e;
    }

    Iter Begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? Iter(EndPtr(), NULL)
            : Iter(pHead ? pCurrHeadPos : NULL, pHead);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSResource_REntryCache::RehashClearTombstones() {
    if (Active != 0) {
        BSTObjectArena arena;
        for (uint32_t i = 0; i < TableSize; ++i) {
            Entry* const* slot = &ppTable[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_NiTexture) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = TableSize - 1;
            Entry** b = ppTable;
            uint32_t idx = e->NameID_uiFile & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_NiTexture

// @f4 0x140cbac60  bsresource/BSResourceEntryDB.h:1483
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_RequestUserCreate {
// BSResource_EntryDB_BSTextureDB_DBTraits_RequestUserCreate: finds the object for a key in the owner's table (BSResource_REntryCache_Acquire_NiTexture_BSTextureDB with the matcher BSResource_REntryCache_NoOpFunctor_NiTexture) and
// hands it to the given holder (BSResource_RHandleType_operator_assign_TESDataHandler); when the holder already holds that object it is cleared first. Returns
// BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void BSResource_REntryCache_NoOpFunctor_NiTexture(void* item);   // the matcher
FoundObject* BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(ObjectTable* table, void* key, Matcher matcher);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(FoundObject* object);

struct BSResource_RHandleType
{
    void BSResource_RHandleType_operator_assign_TESDataHandler(FoundObject* object);   // holds the object

    FoundObject* pEntry;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct BSResource_EntryDB_BSTextureDB_DBTraits
{
    uint32_t BSResource_EntryDB_BSTextureDB_DBTraits_RequestUserCreate(void* key, BSResource_RHandleType& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t BSResource_EntryDB_BSTextureDB_DBTraits::BSResource_EntryDB_BSTextureDB_DBTraits_RequestUserCreate(void* arID, BSResource_RHandleType& arResult)
{
    uint32_t eresult = 8;
    FoundObject* found = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(&table, arID, BSResource_REntryCache_NoOpFunctor_NiTexture);
    if (found)
    {
        if (arResult.pEntry == found)
            arResult.BSResource_RHandleType_operator_assign_TESDataHandler(0);
        eresult = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(found);
    }
    arResult.BSResource_RHandleType_operator_assign_TESDataHandler(found);
    return eresult;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_RequestUserCreate

// @f4 0x140cbacd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiTexture {
struct BSTObjectArena {
    char pad[0x10];
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    SlotBlock* pCurrHeadPos;
    unsigned int Size;
};

void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* queue, unsigned long long size);

void** BSTObjectArena_Reserve_NiTexture(BSTObjectArena* queue)
{
    if (queue->pCurr == 0 || queue->pCurrAddPos == queue->pCurr->slots + 128) {
        SlotBlock* block = queue->pAvail;
        if (block != 0) {
            queue->pAvail = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->ppTail = block;
            queue->ppTail = &block->next;
        }
        queue->pCurr = block;
        queue->pCurrAddPos = block->slots;
        if (queue->pCurrHeadPos == 0) {
            queue->pCurrHeadPos = block;
        }
    }
    void** slot = queue->pCurrAddPos;
    ++queue->Size;
    queue->pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_NiTexture

// @f4 0x140cbad60  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_NiTexture {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct BSResource_REntryCache
{
    void* m_flags;            // 00
    HashKey** ppTable;      // 08
    unsigned int TableSize;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_NiTexture(BSResource_REntryCache* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int toexamine = table->TableSize;
    unsigned int mask = toexamine - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->ppTable[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            toexamine = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                toexamine = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--toexamine != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_NiTexture

// @f4 0x140cbae90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_float_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_BSFixedString_ptr_float {
    const FixedStr* Key;
    uint8_t val[8];
    BSTScatterTableEntry_BSFixedString_ptr_float* pNext;
};

struct ScatterTable;
extern BSTScatterTableEntry_BSFixedString_ptr_float* BSTScatterTableKernel_GetNewEntry_BSFixedString_float(ScatterTable* table, BSTScatterTableEntry_BSFixedString_ptr_float* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_BSFixedString_ptr_float* sentinel;

    bool SetAt(BSTScatterTableEntry_BSFixedString_ptr_float* entries, uint32_t hash, BSTScatterTableEntry_BSFixedString_ptr_float* srcEntry);
};

// src: PC_PDB_2019 0x140cbae90
bool ScatterTable::SetAt(BSTScatterTableEntry_BSFixedString_ptr_float* entries, uint32_t auiHashValue, BSTScatterTableEntry_BSFixedString_ptr_float* apEntry) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_BSFixedString_ptr_float* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float), apEntry, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float));
            phead->pNext = sentinel;
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_BSFixedString_ptr_float* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedString_float(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key->pData, 0);
            BSTScatterTableEntry_BSFixedString_ptr_float* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float), apEntry, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float), phead, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float), apEntry, sizeof(BSTScatterTableEntry_BSFixedString_ptr_float));
                phead->pNext = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_float_BSTScatterTableHeapAllocator

// @f4 0x140cbaff0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCharacterMorph_Group(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator

// @f4 0x140cbb140  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Group(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_BSTScatterTableHeapAllocator

// @f4 0x140cbb290  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint8_t valueBytes[0x1c];
    BSTScatterTableEntry* pNext;
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const BSTScatterTableEntry* entry);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(BSTScatterTableEntry), apEntry, sizeof(BSTScatterTableEntry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            BSTScatterTableEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
            BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(BSTScatterTableEntry), apEntry, sizeof(BSTScatterTableEntry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(BSTScatterTableEntry), apEntry, sizeof(BSTScatterTableEntry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator

// @f4 0x140cbb3e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator

// @f4 0x140cbb570  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_Preset(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_Preset(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2

// @f4 0x140cbb6c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Template_Entry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2

// @f4 0x140cbb810  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_float(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_float_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_float(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_float_BSTScatterTableHeapAllocator

// @f4 0x140cbb8a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Group_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCharacterMorph_Group(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Group_BSTScatterTableHeapAllocator

// @f4 0x140cbb930  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSCharacterTint_ChargenUtils_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterTint_Template_Group_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Group(map);
    }
}

// @f4 0x140cbb9c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSChargenUtils(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSChargenUtils(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSChargenUtils_AxisRemappingData_BSTScatterTableHeapAllocator

// @f4 0x140cbba50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_LooksMenuEvent(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_LooksMenuEvent_EventType_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_LooksMenuEvent(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_LooksMenuEvent_EventType_BSTScatterTableHeapAllocator

// @f4 0x140cbbae0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Preset(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Preset(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils_2

// @f4 0x140cbbb70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSCharacterTint_Template_Entry(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTArray_BGSCharacterTint_ChargenUtils_2

// @f4 0x140cbbe90  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long Ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiTexture(LockVal* lockVal, BSSafeSleep* arSleeper) {
    LockVal desired;
    desired.Ctrl = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.Ctrl = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->Ctrl, desired.Ctrl, expected.Ctrl) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->Ctrl);
        if (arSleeper->uiCounter < 10000) {
            ++(arSleeper->uiCounter);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_NiTexture

// @f4 0x142a9b0a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ChargenUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ChargenUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ChargenUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ChargenUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ChargenUtils

// @f4 0x142a9b0d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ChargenUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9b0e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils

// @f4 0x142a9b0f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils

// @f4 0x142a9b100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils

// @f4 0x142a9b110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils

// @f4 0x142a9b120  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ChargenUtils {
extern float DEG_1_ChargenUtils;
extern float DEG_15_ChargenUtils;

void init_DEG_15_ChargenUtils()
{
	DEG_15_ChargenUtils = 15.0f * DEG_1_ChargenUtils;
}
}   // namespace ns_init_DEG_15_ChargenUtils

// @f4 0x142a9b140  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ChargenUtils {
extern float DEG_TO_RAD_ChargenUtils;
extern float DEG_1_ChargenUtils;

void init_DEG_1_ChargenUtils()
{
    DEG_1_ChargenUtils = DEG_TO_RAD_ChargenUtils;
}
}   // namespace ns_init_DEG_1_ChargenUtils

// @f4 0x142a9b160  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ChargenUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ChargenUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ChargenUtils, 0);
}

// @f4 0x142a9b170  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ChargenUtils {
extern float fHk2BSScaleSC_ChargenUtils;
extern float fBS2HkScaleSC_ChargenUtils;

float init_bhkConvert_fBS2HkScaleSC_ChargenUtils()
{
    fBS2HkScaleSC_ChargenUtils = 1.0f / fHk2BSScaleSC_ChargenUtils;
    return 1.0f / fHk2BSScaleSC_ChargenUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ChargenUtils

// @f4 0x142a9b190  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ChargenUtils {
extern float DEG_15_ChargenUtils;
extern float fMaxAngleToConsiderForwardC_ChargenUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ChargenUtils()
{
    fMaxAngleToConsiderForwardC_ChargenUtils = DEG_15_ChargenUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ChargenUtils

// @f4 0x142a9b1b0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_ChargenUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ChargenUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ChargenUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ChargenUtils = DEG_15_ChargenUtils;
}

// @f4 0x142a9b1d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ChargenUtils {
extern float DEG_1_ChargenUtils;
extern float fSmallAngleS_ChargenUtils;

void init_Movement_Constants_fSmallAngleS_ChargenUtils()
{
    fSmallAngleS_ChargenUtils = DEG_1_ChargenUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ChargenUtils

// @f4 0x142a9b1f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ChargenUtils {
extern float DEG_1_ChargenUtils;
extern float fSmallAngleSpeedS_ChargenUtils;

void init_Movement_Constants_fSmallAngleSpeedS_ChargenUtils()
{
    fSmallAngleSpeedS_ChargenUtils = DEG_1_ChargenUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ChargenUtils

// @f4 0x142a9b270  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ChargenUtils {
extern float fBS2HkScaleSC_ChargenUtils;
extern float vBS2HkScaleSC_ChargenUtils;
extern float vBS2HkScaleSC_m128_f32_1_ChargenUtils;
extern float vBS2HkScaleSC_m128_f32_2_ChargenUtils;

void init_bhkConvert_vBS2HkScaleSC_ChargenUtils()
{
	vBS2HkScaleSC_ChargenUtils = fBS2HkScaleSC_ChargenUtils;
	vBS2HkScaleSC_m128_f32_1_ChargenUtils = fBS2HkScaleSC_ChargenUtils;
	vBS2HkScaleSC_m128_f32_2_ChargenUtils = fBS2HkScaleSC_ChargenUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ChargenUtils

// @f4 0x142a9b2a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ChargenUtils {
extern float fHk2BSScaleSC_ChargenUtils;
extern float vHk2BSScaleSC_ChargenUtils;
extern float vHk2BSScaleSC_m128_f32_1_ChargenUtils;
extern float vHk2BSScaleSC_m128_f32_2_ChargenUtils;

void init_bhkConvert_vHk2BSScaleSC_ChargenUtils()
{
	vHk2BSScaleSC_ChargenUtils = fHk2BSScaleSC_ChargenUtils;
	vHk2BSScaleSC_m128_f32_1_ChargenUtils = fHk2BSScaleSC_ChargenUtils;
	vHk2BSScaleSC_m128_f32_2_ChargenUtils = fHk2BSScaleSC_ChargenUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ChargenUtils

// @f4 0x142bd7550
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd75b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ChargenUtils

// @f4 0x142bd75c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ChargenUtils

// @f4 0x142bd75d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ChargenUtils

// @f4 0x142bd75e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ChargenUtils
