// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <utility>
#include <cstdint>
#include "shared/ArenaPage.h"
#include "shared/BlockPool.h"
#include "shared/Collector.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "Setting.h"
#include "shared/RefCountedObject.h"
#include "shared/SubgraphHandle.h"
#include "AIProcess.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BGSObjectInstance.h"
#include "IAnimationGraphManagerHolder.h"
#include "Actor.h"
#include "IKeywordFormBase.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/RefCounted.h"
#include "types/BSPassByTargetTriggerModifierInterface.h"
#include "types/BSIDirectAtModifierSingleton.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSKeyword.h"
#include "types/BSAlignBoneModifierInterface.h"
#include "types/BSDirectAtModifierInterface.h"
#include "types/BSLookAtModifierInterface.h"
#include "types/EquippedItem.h"
#include "types/EquippedWeapon.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphManager.h"
#include "types/ScrapHeap.h"
#include "types/TESRace.h"
#include "shared/NiQuaternion.h"
#include "types/AnimationFileManagerSingleton.h"
#include "NiRefObject.h"
#include "types/BShkbAnimationGraphSwapData.h"
#include "enums/BSContainer.h"
#include "types/ActionInput.h"
#include "types/TESActionData.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTObjectArena_BSTTuple_BSTTuple_BSFixedString.h"
#include "layout/BSTSmartPointer_BShkbAnimationGraph.h"

// @f4 0x140f90250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSystemUtils_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSAnimationSystemUtils_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_3917b636_operator_call

// @f4 0x140f902a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSystemUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSystemUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimationSystemUtils_lambda_4b841932_operator_call

// @f4 0x140f90300  game/ai/AIProcess.h:1380
namespace ns_BGSAnimationSystemUtils_lambda_60fd6728_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSAnimationSystemUtils_lambda_60fd6728_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_60fd6728_operator_call

// @f4 0x140f90330  game/ai/AIProcess.h:1395
namespace ns_BGSAnimationSystemUtils_lambda_ed62f482_operator_call {


void __fastcall BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* a1, const EquippedWeapon* a2);

__int64 __fastcall BGSAnimationSystemUtils_lambda_ed62f482_operator_call(const EquippedWeapon* self, const EquippedWeapon* arEquippedWeapon)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(self->Item.pObject, arEquippedWeapon);
	return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_ed62f482_operator_call

// @f4 0x140f90670  game/ai/animation/BGSAnimationSystemUtils.cpp:227
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalSaveGame()
{
    return false;
}

// @f4 0x140f90680  game/ai/animation/BGSAnimationSystemUtils.cpp:235
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalLoadGame()
{
    return false;
}

// @f4 0x140f90850  game/ai/animation/BGSAnimationSystemUtils.cpp:269
namespace ns_BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor {
class BSFixedString {
public:
  const char *pData;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  bool operator==(const BSFixedString &rhs) const { return pData == rhs.pData; }
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char cBuffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->cBuffer + sizeof(pPage->cBuffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0),
        Size(0) {}
  ~BSTObjectArena() throw();

  __forceinline unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const throw() {
    const T *pPos = pCurrAddPos;
    if (pCurr &&
        reinterpret_cast<const char *>(pCurrAddPos) >=
            pCurr->cBuffer + sizeof(pCurr->cBuffer) &&
        pCurr->pNext)
      pPos = reinterpret_cast<const T *>(pCurr->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pAvail;
    if (pPage)
      pAvail = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppTail = pPage;
      ppTail = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) throw() {
    if (!pCurr || reinterpret_cast<char *>(pCurrAddPos) ==
                      pCurr->cBuffer + sizeof(pCurr->cBuffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pCurr = pPage;
      else
        pCurr = 0;
      if (!pCurrHeadPos)
        pCurrHeadPos = reinterpret_cast<T *>(pPage);
      pCurrAddPos = reinterpret_cast<T *>(pPage);
    }
    ++Size;
    T *pItem = pCurrAddPos++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  T *pCurrAddPos;
  T *pCurrHeadPos;
  unsigned Size;
};

class ExtraDataList;
class Actor {
public:
  char referenceState[0x100];
  ExtraDataList *spExtraList;
};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned) throw();
};
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer *, BSFixedString &) throw();
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;
class ExtraDataList {
public:
  void SetSavedDynamicIdles(const BSFixedString &,
                            const FilenameArena &) throw();
};
namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f90850
void LoadActiveDynamicIdlesForActor(Actor &arActor,
                                    BGSLoadGameBuffer *apLoadGameBuffer) {
  BSFixedString projectName;
  BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, projectName);
  unsigned uinumIdleToLoad = 0;
  apLoadGameBuffer->LoadDataEndian(&uinumIdleToLoad, 4, 4);
  FilenameArena filenameToLoadA;
  unsigned ui = 0;
  if (ui >= uinumIdleToLoad)
    return;
  do {
    BSFixedString filename;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, filename);
    if (filenameToLoadA.FindIndex(filename) == ~0u)
      filenameToLoadA.push_back(filename);
  } while (++ui < uinumIdleToLoad);
  if (uinumIdleToLoad)
    arActor.spExtraList->SetSavedDynamicIdles(projectName, filenameToLoadA);
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor

// @f4 0x140f90ab0  game/ai/animation/BGSAnimationSystemUtils.cpp:290
namespace ns_BGSAnimationSystemUtils_ApplyActiveDynamicIdlesForLoadedActor {
class BSFixedString {
public:
    void* data;

    BSFixedString() throw();
    ~BSFixedString() throw();
};


class Actor {
public:
    void* vtable;
    unsigned char padToGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char padToExtraDataList[0xb0];
    ExtraDataList* spExtraList;
};


extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena) throw();
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page) throw();
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* arena) throw();

class BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32 {
public:
    void* pScrapHeap;
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        ppTail = &pHead;
        pHead = 0;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }

    __forceinline void Clear(bool freeMemory) {
        if (Size != 0) {
            ArenaPage** head = &pHead;
            do {
                reinterpret_cast<BSFixedString*>(pCurrHeadPos)->~BSFixedString();
                pCurrHeadPos += sizeof(BSFixedString);
                ArenaPage** next = &pHead->next;
                if (pCurrHeadPos >= reinterpret_cast<char*>(next)) {
                    ArenaPage* nextPage = *next;
                    if (*head == pCurr) {
                        pCurrAddPos = 0;
                        pCurrHeadPos = 0;
                        ppTail = head;
                        pCurr = 0;
                    } else {
                        pCurrHeadPos = reinterpret_cast<char*>(nextPage);
                    }
                    if (!freeMemory) {
                        *next = pAvail;
                        pAvail = *head;
                    } else {
                        BSTObjectArenaScrapAlloc_Deallocate(this, *head);
                    }
                    *head = nextPage;
                }
                --Size;
            } while (Size != 0);
        }

        while (pHead != 0) {
            ArenaPage* page = pHead;
            ArenaPage* next = page->next;
            if (page == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            if (!freeMemory) {
                page->next = pAvail;
                pAvail = page;
            } else {
                BSTObjectArenaScrapAlloc_Deallocate(this, page);
            }
            pHead = next;
        }

        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        if (freeMemory) {
            while (pAvail != 0) {
                ArenaPage* next = pAvail->next;
                BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
                pAvail = next;
            }
        }
    }

    ~BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32() throw() {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(this);
    }
};

static_assert(sizeof(BSFixedString) == 8, "BSFixedString layout");
static_assert(sizeof(ArenaPage) == 0x108, "arena page layout");
static_assert(sizeof(BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32) == 0x40, "arena layout");

struct LoadActiveIdlesCapture {
    BSFixedString* projectName;
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32* loadedDynamicIdleA;
};

struct HkbGraphVisitor {
    LoadActiveIdlesCapture* rFunctor;
};

extern "C" bool ExtraDataList_GetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32* arena);
extern "C" bool AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(void* singleton, const BSAnimationGraphManager* manager);
extern "C" void IAnimationGraphManagerHolder_RevertAnimationGraphManager(IAnimationGraphManagerHolder* holder, bool force);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92(const BSAnimationGraphManager* manager,
                               const HkbGraphVisitor* visitor);
extern "C" void ExtraDataList_SetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               const BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32* arena);
extern "C" void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
extern "C" int atexit_atonexit(void (*destructor)());
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

namespace BGSAnimationSystemUtils {

// src: PC_PDB_2019 0x140f90ab0
void ApplyActiveDynamicIdlesForLoadedActor(Actor& arActor,
                                           const BSAnimationGraphManager& arAnimationGraphManagerC) {
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32 loadedDynamicIdleA;
    BSFixedString projectName;
    if (ExtraDataList_GetSavedDynamicIdles(arActor.spExtraList, &projectName, &loadedDynamicIdleA)) {
        if (AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, &arAnimationGraphManagerC)) {
            IAnimationGraphManagerHolder_RevertAnimationGraphManager(&arActor.graphHolder, false);
        }
        LoadActiveIdlesCapture loadActiveIdles = { &projectName, &loadedDynamicIdleA };
        HkbGraphVisitor myhkbVisitor = { &loadActiveIdles };
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92(&arAnimationGraphManagerC, &myhkbVisitor);
        loadedDynamicIdleA.Clear(true);
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    ExtraDataList_SetSavedDynamicIdles(arActor.spExtraList, &BSFixedString_QEmptyString_empty, &loadedDynamicIdleA);
}

}
}   // namespace ns_BGSAnimationSystemUtils_ApplyActiveDynamicIdlesForLoadedActor

// @f4 0x140f915c0  game/ai/animation/BGSAnimationSystemUtils.cpp:444
namespace ns_BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor {
#pragma warning(disable : 4700)

extern "C" {
    bool ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* pExtraDataList, void* pOutArray);
    void ExtraDataList_ClearUnrecoverableSubgraphs(void* pExtraDataList);
    void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(void* pManager, void* pFunctor);
    void BSTArrayBase_ctor(void* pBase);
    void BSTArrayBase_dtor(void* pBase);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void* pCore);
}

struct BSAnimationGraphManager {
    void** vtable;  // +0
    volatile long uiRefCount;  // +8
};

struct AnimationGraphManagerHolder {
    void* vtable;  // +0
};

struct Actor {
    unsigned char pad0[0x48];
    AnimationGraphManagerHolder IAnimationGraphManagerHolder;  // +0x48
    unsigned char pad1[0xb0];  // +0x50..0xff
    ExtraDataList* spExtraList_pPtr;  // +0x100
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned int uiAllocSize : 31;  // +0
    unsigned int uiUsingInternalBuffer : 1;  // +0, bit 31
    union {
        void* pExternal;  // +8
        unsigned char inlineBuffer[16];
    } Buffer;
};

struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore ExtendedBuffer;  // +0
    BSTArrayBase base;  // +0x18
};

struct SubBehaviorReleaseFunctor {
    BSTSmallArray* rHandleContainer;  // +0
    Actor* rActorC;               // +8
    unsigned char bShouldPerformRelinkC;         // +0x10
};

struct VisithkbGraphFunctor {
    SubBehaviorReleaseFunctor* rFunctor;  // +0
};

typedef bool (*GetGraphMgrImplFn)(AnimationGraphManagerHolder* self, BSAnimationGraphManager** out);
typedef void (*ManagerDtorFn)(BSAnimationGraphManager* self, int flags);

namespace BGSAnimationSystemUtils {

void ReleaseUnrecoverableSubgraphsForLoadedActor(Actor& arActor)  // src: PC_PDB_2019 0x140f915c0
{
    BSTSmallArray savedActiveButReleasedSubgraphHandleA;
    BSTSmallArrayHeapAllocatorCore* core = &savedActiveButReleasedSubgraphHandleA.ExtendedBuffer;
    core->uiAllocSize = 0;
    core->uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(&savedActiveButReleasedSubgraphHandleA.base);
    if (ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(arActor.spExtraList_pPtr, &savedActiveButReleasedSubgraphHandleA))
    {
        BSAnimationGraphManager* graphManager = nullptr;
        BSAnimationGraphManager* v2 = graphManager;
        if (savedActiveButReleasedSubgraphHandleA.base.size != 0)
        {
            bool gotManager = ((GetGraphMgrImplFn*)arActor.IAnimationGraphManagerHolder.vtable)[4](
                &arActor.IAnimationGraphManagerHolder, &graphManager);
            v2 = graphManager;
            if (gotManager)
            {
                SubBehaviorReleaseFunctor releaseFunctor;
                VisithkbGraphFunctor visitFunctor;
                releaseFunctor.rActorC = &arActor;
                releaseFunctor.rHandleContainer = &savedActiveButReleasedSubgraphHandleA;
                releaseFunctor.bShouldPerformRelinkC = 1;
                visitFunctor.rFunctor = &releaseFunctor;
                BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(graphManager, &visitFunctor);
                v2 = graphManager;
            }
        }
        BSAnimationGraphManager* finalManager = graphManager;
        if (finalManager != nullptr && _InterlockedDecrement(&finalManager->uiRefCount) == 0)
            ((ManagerDtorFn*)finalManager->vtable)[0](finalManager, 1);
        ExtraDataList_ClearUnrecoverableSubgraphs(arActor.spExtraList_pPtr);
    }
    if (savedActiveButReleasedSubgraphHandleA.ExtendedBuffer.uiUsingInternalBuffer != 0 || savedActiveButReleasedSubgraphHandleA.ExtendedBuffer.Buffer.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&savedActiveButReleasedSubgraphHandleA.ExtendedBuffer);
        savedActiveButReleasedSubgraphHandleA.base.size = 0;
    }
    BSTArrayBase_dtor(&savedActiveButReleasedSubgraphHandleA.base);
}

}  // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor

// @f4 0x140f916b0  game/ai/animation/BGSAnimationSystemUtils.cpp:540
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role {


struct BSTSmallArray_SubgraphHandle_2; // src: PDB 1.10.155

enum class BGSAnimationSubGraphDataSingleton_Role : int8_t {};  // src: PDB 1.10.155
enum class IO_TASK_PRIORITY : int8_t {};                         // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<IKeywordFormBase const*>  // src: PDB 1.10.155
struct BSScrapArray_IKeywordFormBase {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);                       // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve  // src: PDB 1.10.155
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);                       // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);         // BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155

// BGSAnimationSystemUtils::RequestAnimationSubGraph (overload)  // src: PDB 1.10.155
extern "C" bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_BSScrapArray(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    BSScrapArray_IKeywordFormBase* arTargetA,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA);

// BGSAnimationSystemUtils::RequestAnimationSubGraph  // src: PC_PDB_2019 0x140f916b0
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role(
    const Actor& arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    const IKeywordFormBase& arTarget,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA)
{
    BSScrapArray_IKeywordFormBase targetA;
    targetA.allocator.pScrapHeap = nullptr;
    targetA.allocator.pBuffer = nullptr;
    targetA.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&targetA.base);

    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &targetA.allocator;
    BSTArrayBase_InitialReserve(&targetA.base, &functor, 1u, 8u);

    functor.pAllocator = &targetA.allocator;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(&targetA.base, &functor, targetA.allocator.uiAllocSize, 8u);

    IKeywordFormBase const** pSlot =
        reinterpret_cast<IKeywordFormBase const**>(targetA.allocator.pBuffer) + index;
    if (pSlot != nullptr) {
        *pSlot = &arTarget;
    }

    bool result = BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_BSScrapArray(&arActorC, areRole, &targetA, arePriorityC, arSubGraphHandleA);

    if (targetA.allocator.pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate(&targetA.allocator);
        targetA.base.size = 0;
    }
    BSTArrayBase_dtor(&targetA.base);
    return result;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role

// @f4 0x140f91b80  game/ai/animation/BGSAnimationSystemUtils.cpp:585
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSScrapArray_SubgraphIdentifier {
// src: reasoned 0x140f91b80
enum IO_TASK_PRIORITY { IO_DUMMY };
template <class T> class BSScrapArray;
template <int N, class T> class BSTSmallArrayX;
template <class T, int N> class BSTSmallArray;
template <class A, class B> struct BSTTuple;
template <class T, class A, int N> class BSTObjectArena;
struct BGSAnimationSubGraphDataSingleton { enum Role { R_DUMMY }; };
class Actor {
public:
    TESRace* GetRace() const { return ((::Actor *)this)->GetVisualsRace(); }
};
typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> Arena;
namespace BGSAnimationSystemUtils {
    bool RequestAnimationSubGraph(const Actor&, const TESRace&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&, Arena*);
    bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
}
bool BGSAnimationSystemUtils::RequestAnimationSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManager, const BGSAnimationSubGraphDataSingleton::Role& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA, const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA, BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphIDA) {
    TESRace* race = arActorC.GetRace();
    if (!race) return false;
    return RequestAnimationSubGraph(arActorC, *race, arAnimationGraphManager, areRole, arTargetA, arePriorityC, arSubGraphHandleA, arSubGraphIDA, 0);
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSScrapArray_SubgraphIdentifier

// @f4 0x140f91c10  game/ai/animation/BGSAnimationSystemUtils.cpp:707
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace {
struct ChunkQueue {
    void* pScrapHeap;
    ~ChunkQueue() throw();
};


struct Pending {
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* d[2];
    void* pCurrHeadPos;
    unsigned int Size;
    void init() { pHead = 0; ppTail = &pHead; pCurr = 0; d[0] = 0; d[1] = 0; pCurrHeadPos = 0; Size = 0; }
};

struct Context {
    ChunkQueue* queue;
    void* p1;
    unsigned int v1;
    Actor* owner;
    void* p2;
    unsigned int v2;
    void* p3;
    void* p4;
    bool flag;
    bool result;
};

struct Frame {
    ChunkQueue queue;
    Pending pend;
    Context ctx;
};

void BSTObjectArenaScrapAllocBase_ctor(ChunkQueue* q) throw();
void BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(void* a, Context** f) throw();
void BSTObjectArena_CopyTo_BSTTuple(ChunkQueue* q, void* p) throw();
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(ChunkQueue* q, void* p) throw();

bool BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace(Actor* arActorC, void* arRaceC, void* arAnimationGraphManager, unsigned int* areRole,
                   Context* arTargetA, unsigned int* arePriorityC, void* arSubGraphHandleA, void* arSubGraphIDA, void* apIdleManagerRootsA)
{
    Frame idleManagerRootsA;
    ChunkQueue& queue = idleManagerRootsA.queue;
    Context& ctx = idleManagerRootsA.ctx;
    BSTObjectArenaScrapAllocBase_ctor(&queue);
    idleManagerRootsA.pend.d[0] = 0;
    idleManagerRootsA.pend.d[1] = 0;
    idleManagerRootsA.pend.ppTail = &idleManagerRootsA.pend.pHead;
    idleManagerRootsA.pend.pHead = 0;
    ctx.queue = &queue;
    ctx.p1 = arRaceC;
    idleManagerRootsA.pend.pCurr = 0;
    ctx.v1 = *areRole;
    idleManagerRootsA.pend.pCurrHeadPos = 0;
    ctx.p2 = arTargetA;
    idleManagerRootsA.pend.Size = 0;
    ctx.v2 = *arePriorityC;
    ctx.p3 = arSubGraphHandleA;
    ctx.p4 = arSubGraphIDA;
    ctx.owner = arActorC;
    ctx.flag = true;
    ctx.result = false;
    arTargetA = &ctx;
    BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(arAnimationGraphManager, &arTargetA);
    bool breturnVal = ctx.result;
    if (breturnVal) {
        if (apIdleManagerRootsA)
            BSTObjectArena_CopyTo_BSTTuple(&queue, apIdleManagerRootsA);
        else if (arActorC->pCurrentProcess)
            BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(&queue, arActorC->pCurrentProcess);
    }
    return breturnVal;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_TESRace

// @f4 0x140f92190  game/ai/animation/BGSAnimationSystemUtils.cpp:1053
namespace ns_BGSAnimationSystemUtils_RunActionOnActor_bool {
void BSFixedString_ctor(FixedString* string, const char* text) throw();
void BSFixedString_dtor(FixedString* string) throw();

// Owns an interned string for the lifetime of a scope.
struct ScopedFixedString : FixedString
{
    explicit ScopedFixedString(const char* text) { BSFixedString_ctor(this, text); }
    ~ScopedFixedString() { BSFixedString_dtor(this); }
};

struct Actor
{
    bool BGSAnimationSystemUtils_RunActionOnActor_bool(const char* name, bool flag);
};

bool BGSAnimationSystemUtils_RunActionOnActorGetFile(Actor* lookup, const char* name, const FixedString& internedName, bool flag) throw();

// Interns the name, then looks it up with both forms.
bool Actor::BGSAnimationSystemUtils_RunActionOnActor_bool(const char* arActionData, bool abAllowActiveButReleasedRoots)
{
    ScopedFixedString unusedReturn(arActionData);
    return BGSAnimationSystemUtils_RunActionOnActorGetFile(this, arActionData, unusedReturn, abAllowActiveButReleasedRoots);
}
}   // namespace ns_BGSAnimationSystemUtils_RunActionOnActor_bool

// @f4 0x140f92450  game/ai/animation/BGSAnimationSystemUtils.cpp:1095
namespace ns_BGSAnimationSystemUtils_RunActionOnActor_BSFixedString {
extern "C" bool RunActionOnActorHelper(void* out, void* a, void* b);

struct Actor {
    uint8_t unk00[0x48];
    void* vtable;
};


extern "C" bool BGSAnimationSystemUtils_RunActionOnActor_BSFixedString(Actor& self, void* arActionData, void* arDynamicAnimationFilenameC)
{
    void* vtbl = self.vtable;
    void** slot = &self.vtable;
    void* result;
    bool ok = false;
    typedef bool (*Fn)(void*, void**);
    result = nullptr;
    if (reinterpret_cast<Fn>(reinterpret_cast<void**>(vtbl)[4])(slot, &result)) {
        ok = RunActionOnActorHelper(&result, arActionData, arDynamicAnimationFilenameC);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    return ok;
}
}   // namespace ns_BGSAnimationSystemUtils_RunActionOnActor_BSFixedString

// @f4 0x140f924d0  game/ai/animation/BGSAnimationSystemUtils.cpp:1108
namespace ns_BGSAnimationSystemUtils_IsIdleLoading {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_IsLoading(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct TESObjectREFR {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_IsIdleLoading(TESObjectREFR* arActorC, void* arDynamicAnimationFilenameC)
{
    bool bretVal = false;
    void* spmanager = nullptr;
    if (BSFixedString_QLength(arDynamicAnimationFilenameC)) {
        void* vtbl = arActorC->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(arActorC) + 0x48, &spmanager)) {
            bretVal = AnimationFileManagerSingleton_IsLoading(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, arDynamicAnimationFilenameC, &spmanager);
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(spmanager);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            delete reinterpret_cast<BSAnimationGraphManager*>(rc);
        }
    }
    return bretVal;
}
}   // namespace ns_BGSAnimationSystemUtils_IsIdleLoading

// @f4 0x140f92560  game/ai/animation/BGSAnimationSystemUtils.cpp:1124
namespace ns_BGSAnimationSystemUtils_CancelLoadingIdle {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_CancelIdle(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct TESObjectREFR {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_CancelLoadingIdle(TESObjectREFR* arActorC, void* arDynamicAnimationFilenameC)
{
    bool bretVal = false;
    void* spmanager = nullptr;
    if (BSFixedString_QLength(arDynamicAnimationFilenameC)) {
        void* vtbl = arActorC->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(arActorC) + 0x48, &spmanager)) {
            bretVal = AnimationFileManagerSingleton_CancelIdle(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, arDynamicAnimationFilenameC, &spmanager);
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(spmanager);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            delete reinterpret_cast<BSAnimationGraphManager*>(rc);
        }
    }
    return bretVal;
}
}   // namespace ns_BGSAnimationSystemUtils_CancelLoadingIdle

// @f4 0x140f92990  game/ai/animation/BGSAnimationSystemUtils.cpp:1219
namespace ns_BGSAnimationSystemUtils_GetProjectForActor {
class TESModel
{
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6();
    virtual void* Apply();           // slot 7 (+0x38)
    char pad08[0x30 - 0x8];
};

struct Data
{
    char pad00[0x2e8];
    TESModel slots[1];        // 0x2e8
};

class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual Data* GetData();    // slot 145 (+0x488)

    void* BGSAnimationSystemUtils_GetProjectForActor();
};

int Actor_GetAnimationSex(Actor* self);

void* Actor::BGSAnimationSystemUtils_GetProjectForActor()
{
    Data* praceC = GetData();
    if (praceC)
        return praceC->slots[Actor_GetAnimationSex(this)].Apply();
    return 0;
}
}   // namespace ns_BGSAnimationSystemUtils_GetProjectForActor

// @f4 0x140f929f0  game/ai/animation/BGSAnimationSystemUtils.cpp:1228
extern uint8_t bUseContoursToControlSpeedS_uValue_str;

uint8_t Actor_IsGraphSetGraphDriven();

bool BGSAnimationSystemUtils_UseSpeedContoursForMovementCalculations()
{
    if (bUseContoursToControlSpeedS_uValue_str != 0) {
        if (Actor_IsGraphSetGraphDriven() != 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x140f92b90  game/ai/animation/BGSAnimationSystemUtils.cpp:1290
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper {
class Actor;
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX


class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                               m_tracks->m_trackHeaders[0].m_dataOffset);
  }
};

class TESObjectREFR;
struct TESObjectREFRVtbl {
  void *pad[146];
  void (*GetTransform)(const TESObjectREFR *, NiTransform &);
};
class TESObjectREFR {
public:
    Actor* IsActor() { return formType == ACHR_ID ? reinterpret_cast<Actor*>(this) : 0; }
public:
  TESObjectREFRVtbl *vtbl;
  char pad08[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  void GetActorTransform(NiTransform &arOutTransform) const;
};

class BShkbAnimationGraph {
public:
  char pad000[0x380];
  TESObjectREFR *pRefr;
};

class hkbBehaviorGraph {
public:
  char pad000[0x30];
  BShkbAnimationGraph *m_userData;
};

class hkbCharacter {
public:
  char pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad38[0x80 - 0x38];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbCharacter *getCharacter() const { return m_character; }
  hkbBehaviorGraph *getRootBehavior() const;
};
inline hkbBehaviorGraph *hkbContext::getRootBehavior() const {
  return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
}

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f92b90
void TransformTargetLocationToCharacterWorldSpaceHelper(const hkbContext &arContext, hkVector4f &arLocation) {
  hkbCharacter *pCharacter = arContext.getCharacter();
  if (!pCharacter)
    return;
  hkbBehaviorGraph *pBehavior = arContext.getRootBehavior();
  if (!pBehavior || !pBehavior->m_userData || !pBehavior->m_userData->pRefr)
    return;
  TESObjectREFR *pRefr = pBehavior->m_userData->pRefr;
  Actor *pActor = pRefr->IsActor();
  NiTransform kTransform;
  if (pActor)
    pActor->GetActorTransform(kTransform);
  else
    pRefr->vtbl->GetTransform(pRefr, kTransform);
  NiQuaternion quat;
  quat.FromRotation(kTransform.m_Rotate);
  hkQsTransformf characterhkTransform;
  characterhkTransform.m_rotation.m_vec(0) = quat.x;
  characterhkTransform.m_rotation.m_vec(1) = quat.y;
  characterhkTransform.m_rotation.m_vec(2) = quat.z;
  characterhkTransform.m_rotation.m_vec(3) = quat.w;
  characterhkTransform.m_rotation.normalize();
  __m128 translateAndScale = _mm_load_ps(&kTransform.m_Translate.x);
  characterhkTransform.m_translation.m_quad = _mm_and_ps(DirectX::g_XMMask3, translateAndScale);
  characterhkTransform.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 255);
  arLocation.setTransformedInversePos(characterhkTransform, arLocation);
  arLocation.setTransformedPos(arContext.getCharacter()->m_generatorOutput->accessWorldFromModel(), arLocation);
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140f92d10  game/ai/animation/BGSAnimationSystemUtils.cpp:1305
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace {
class Actor;
// Bind the shared Havok inlines to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo
#undef g_vectorfConstants

extern const hkQuadFloat32 DirectX_g_XMMask3; // XYZ lane mask


class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    float m_Translate[3];
    float m_fScale;
};


class TESObjectREFR
{
public:
    const Actor* IsActor() const { return formType == ACHR_ID ? reinterpret_cast<const Actor*>(this) : 0; }
public:
    enum FormType
    {
        kActorCharacter = 0x41
    };

    struct VirtualFunctions
    {
        void* precedingSlots[0x490 / sizeof(void*)];
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* virtualFunctions;
    char precedingFormFields[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    char precedingGraphFields[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    char precedingNodeFields[0x30];
    const BShkbAnimationGraph* m_userData;
};

class hkbGeneratorOutput
{
public:
    const hkQsTransformf& getWorldFromModel() const
    {
        const char* data = reinterpret_cast<const char*>(m_tracks);
        return *reinterpret_cast<const hkQsTransformf*>(data + m_tracks->worldFromModelOffset);
    }

    struct TrackData
    {
        char precedingHeaderFields[0x14];
        short worldFromModelOffset;
    };

    const TrackData* m_tracks;
};

class hkbCharacter
{
public:
    char precedingCharacterFields[0x30];
    const hkbGeneratorOutput* m_generatorOutput;
    char interveningCharacterFields[0x48];
    const hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    const hkbCharacter* m_character;
    const hkbBehaviorGraph* m_rootBehavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f92d10
void TransformWorldSpacePoseToCharacterWorldSpace(const hkbContext& arContext, hkQsTransformf* apPose,
                                                 unsigned int aNumBones)
{
    if (!arContext.m_character) {
        return;
    }

    const hkbBehaviorGraph* behavior = arContext.m_rootBehavior;
    if (!behavior) {
        behavior = arContext.m_character->m_behaviorGraph;
        if (!behavior) {
            return;
        }
    }

    const BShkbAnimationGraph* graph = behavior->m_userData;
    if (!graph) {
        return;
    }

    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    const Actor* actor = holder->IsActor();
    hkQsTransformf characterhkTransform;
    {
        NiTransform referenceTransform;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->virtualFunctions->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion rotation;
        rotation.FromRotation(referenceTransform.m_Rotate);
        hkVector4f& components = characterhkTransform.m_rotation.m_vec;
        components(0) = rotation.x;
        components(1) = rotation.y;
        components(2) = rotation.z;
        components(3) = rotation.w;
        characterhkTransform.m_rotation.normalize();

        const hkQuadFloat32 translationAndScale = _mm_load_ps(referenceTransform.m_Translate);
        characterhkTransform.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale);
        characterhkTransform.m_scale.m_quad =
            _mm_shuffle_ps(translationAndScale, translationAndScale, _MM_SHUFFLE(3, 3, 3, 3));
    }

    const hkQsTransformf& characterWorldFromModel = arContext.m_character->m_generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < aNumBones; ++bone) {
        hkQsTransformf inverseReferenceWorldFromModel;
        inverseReferenceWorldFromModel.m_translation.setRotatedInverseDir(characterhkTransform.m_rotation,
                                                                         characterhkTransform.m_translation);
        inverseReferenceWorldFromModel.m_translation.setNeg<4>(inverseReferenceWorldFromModel.m_translation);
        inverseReferenceWorldFromModel.m_rotation.setInverse(characterhkTransform.m_rotation);
        hkVector4f referenceScale;
        referenceScale.load4a(&characterhkTransform.m_scale(0));
        inverseReferenceWorldFromModel.m_scale.setReciprocal(referenceScale);
        inverseReferenceWorldFromModel.m_scale.zeroComponent<3>();
        apPose[bone].setMul(inverseReferenceWorldFromModel, apPose[bone]);
        apPose[bone].setMul(characterWorldFromModel, apPose[bone]);
        apPose[bone].fastRenormalize();
    }
}
}
}   // namespace ns_BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93170  game/ai/animation/BGSAnimationSystemUtils.cpp:1328
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace {
class Actor;
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const __m128 DirectX_g_XMMask3;  // Mask for the three translation components.


class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    float m_Translate[3];
    float m_fScale;
};


class TESObjectREFR
{
public:
    const Actor* IsActor() const { return formType == ACHR_ID ? reinterpret_cast<const Actor*>(this) : 0; }
public:
    enum FormType : unsigned char { kActor = 0x41 };

    struct VirtualFunctions
    {
        void (*precedingSlots[0x490 / sizeof(void*)])();
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* vtable;
    unsigned char precedingFormFields[0x12];
    FormType formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    unsigned char graphState[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    unsigned char generatorState[0x30];
    BShkbAnimationGraph* m_userData;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        unsigned char header[0x14];
        short m_worldFromModelOffset;
    };

    const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(
            reinterpret_cast<const char*>(m_tracks) + m_tracks->m_worldFromModelOffset);
    }

    Tracks* m_tracks;
};

class hkbCharacter
{
public:
    unsigned char characterState[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    unsigned char animationState[0x48];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f93170
void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& arContext, hkQsTransformf* apPose, unsigned int aNumBones)
{
    if (!arContext.m_character) {
        return;
    }
    const hkbBehaviorGraph* behavior = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph;
    if (!behavior) {
        return;
    }
    const BShkbAnimationGraph* graph = behavior->m_userData;
    if (!graph) {
        return;
    }
    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    hkQsTransformf characterhkTransform;
    {
        __declspec(align(16)) NiTransform referenceTransform;
        referenceTransform.m_fScale = 1.0f;
        const Actor* actor = holder->IsActor();
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->vtable->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion referenceRotation;
        referenceRotation.FromRotation(referenceTransform.m_Rotate);
        characterhkTransform.m_rotation.m_vec(0) = referenceRotation.x;
        characterhkTransform.m_rotation.m_vec(1) = referenceRotation.y;
        characterhkTransform.m_rotation.m_vec(2) = referenceRotation.z;
        characterhkTransform.m_rotation.m_vec(3) = referenceRotation.w;
        characterhkTransform.m_rotation.normalize();
        hkVector4f translationAndScale;
        translationAndScale.load<4>(referenceTransform.m_Translate);
        characterhkTransform.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale.m_quad);
        characterhkTransform.m_scale.setAll(translationAndScale.getComponent<3>());
    }

    const hkQsTransformf& characterWorldFromModel = arContext.m_character->m_generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < aNumBones; ++bone) {
        apPose[bone].setMulInverseMul(characterWorldFromModel, apPose[bone]);
        apPose[bone].setMul(characterhkTransform, apPose[bone]);
    }
}
}
}   // namespace ns_BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93610  game/ai/animation/BGSAnimationSystemUtils.cpp:247
namespace ns_BGSAnimationSystemUtils_lambda_27d4e7fb_operator_call {
struct TaskContext;
struct TaskOwner;
struct TaskQueue;
struct TaskEntry;
struct TaskPayload;

TaskOwner* BShkbAnimationGraph_GetProjectNameImpl(TaskContext* context);
void BSFixedString_operator_assign(TaskEntry* entry, TaskOwner* owner);
void BShkbUtils_GetActiveDynamicIdlesForCharacter(TaskQueue* queue, TaskPayload* payload);

struct TaskContext
{
    struct
    {
        void* owner;
        void* state;
    } taskSlots[28];
    void* queueOwner;
    TaskQueue* queueHead;
};

struct TaskCallback
{
    TaskEntry* projectName;
    TaskPayload* dynamicFilenameA;

    int BGSAnimationSystemUtils_lambda_27d4e7fb_operator_call(TaskContext* context);
};

int TaskCallback::BGSAnimationSystemUtils_lambda_27d4e7fb_operator_call(TaskContext* arhkbAnimationGraph)
{
    TaskOwner* owner = BShkbAnimationGraph_GetProjectNameImpl(arhkbAnimationGraph);
    BSFixedString_operator_assign(projectName, owner);
    BShkbUtils_GetActiveDynamicIdlesForCharacter(reinterpret_cast<TaskQueue*>(&arhkbAnimationGraph->queueHead), dynamicFilenameA);
    return BSContainer::Stop;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_27d4e7fb_operator_call

// @f4 0x140f93680  game/ai/animation/BGSAnimationSystemUtils.cpp:300
namespace ns_BGSAnimationSystemUtils_lambda_c2acaa92_operator_call {

template<class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page { T entries[PageSize]; Page *pNext; };
    Page *pHead, **ppNext, *pTail, *pFree;
    T *pEnd, *pBegin;
    unsigned uiSize;

public:
    struct const_iterator {
        const T *pPos;
        const Page *pPage;
        const_iterator(const T *pos, const Page *page) : pPos(pos), pPage(page) {}
        const_iterator(const const_iterator &other) : pPos(other.pPos), pPage(other.pPage) {}
        const T &operator*() const { return *pPos; }
        bool operator!=(const const_iterator &other) const { return pPos != other.pPos; }
        const_iterator &operator++() {
            ++pPos;
            if (pPos >= pPage->entries + PageSize) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->entries;
            }
            return *this;
        }
    };

    const_iterator end() const {
        const T *pos = pEnd;
        if (pTail && pos >= pTail->entries + PageSize && pTail->pNext)
            pos = pTail->pNext->entries;
        return const_iterator(pos, 0);
    }
    const_iterator begin() const {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }
};

class BShkbAnimationGraph;
extern BSFixedString const &BShkbAnimationGraph_GetProjectNameImpl(BShkbAnimationGraph const *self);
extern bool AnimationFileManagerSingleton_LoadSavedIdle(AnimationFileManagerSingleton const *self, BSFixedString const &arAnimationFilename,
                   unsigned __int64 auiAnimationGraph);
extern AnimationFileManagerSingleton *BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

struct LoadSavedIdleCaptures {
    const BSFixedString &projectName;
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &loadedDynamicIdleA;
};

// The closure arrives as the first argument and the animation graph as the second.
// src: PC_PDB_2019 0x140f93680
int BGSAnimationSystemUtils_lambda_c2acaa92_operator_call(const LoadSavedIdleCaptures *captures, const BShkbAnimationGraph &arhkbAnimationGraphC) {
    int result = 1;
    if (BShkbAnimationGraph_GetProjectNameImpl(&arhkbAnimationGraphC).pData == captures->projectName.pData) {
        for (const BSFixedString &filename : captures->loadedDynamicIdleA)
            AnimationFileManagerSingleton_LoadSavedIdle(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, filename, reinterpret_cast<unsigned __int64>(&arhkbAnimationGraphC));
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_c2acaa92_operator_call

// @f4 0x140f93bf0  game/ai/animation/BGSAnimationSystemUtils.cpp:459
namespace ns_GetAnimationEventForAction {
extern const void* const TESActionData_vftable[];
extern const void* const BGSActionData_vftable[];

union DelayBits {
    float value;
    uint32_t bits;
};

struct ActionString {
    void* pData;
};

struct ActionData {
    const void* vtable;
    uint64_t spRef;
    uint64_t spTargetRef;
    uint64_t pAction;
    uint64_t unk20;
    ActionString unk28;
    ActionString TargetAnimEvent;
    uint32_t iResult;
    __m128i unk40;
    uint32_t uiSequenceIndex;
    uint32_t unk54;
    uint32_t uiFlags;
};

struct ActionTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* firstItem;
};

ActionTable* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* context, int32_t* indexPtr, void* target);
void ActionInput_ctor(ActionData* action, int32_t mode, void* context, void* element, uint64_t handle, uint32_t delayBits);
void BSFixedString_ctor(ActionString* str);
bool ActionInterpreter_InterpretAction(ActionData* action);
void BSFixedString_operator_assign(void* target, ActionString* str);
void BSFixedString_dtor(ActionString* str);
void ActionInput_dtor(ActionData* action);

bool GetAnimationEventForAction(void* apRef, int32_t* indexPtr, void* arEvent)
{
    int32_t index = *indexPtr;
    ActionTable* table = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(apRef, indexPtr, arEvent);
    void* element = (&table->firstItem)[index];

    DelayBits delay;
    delay.value = 0.0f;
    ActionData actionData;
    ActionInput_ctor(&actionData, ActionInput::AP_TRY, apRef, element, 0, delay.bits);
    BSFixedString_ctor(&actionData.unk28);
    BSFixedString_ctor(&actionData.TargetAnimEvent);

    actionData.unk40 = _mm_castps_si128(_mm_setzero_ps());
    actionData.vtable = TESActionData_vftable;
    actionData.iResult = 0;
    actionData.uiSequenceIndex = 0;
    actionData.uiFlags = 0;

    bool breturnVal = ActionInterpreter_InterpretAction(&actionData);
    BSFixedString_operator_assign(arEvent, &actionData.unk28);

    actionData.vtable = BGSActionData_vftable;
    BSFixedString_dtor(&actionData.TargetAnimEvent);
    BSFixedString_dtor(&actionData.unk28);
    ActionInput_dtor(&actionData);
    return breturnVal;
}
}   // namespace ns_GetAnimationEventForAction

// @f4 0x140f93d30  game/ai/animation/BGSAnimationSystemUtils.cpp:744
namespace ns_BGSAnimationSystemUtils_lambda_c2df9635_operator_call {
// Array block with room for N bytes of items inside the object; bit 31 of the capacity word marks the local buffer.
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        char localData[N];
    };  // 0x08

    uint32_t Capacity() const { return capacityAndFlags & 0x7fffffff; }
    void* Data() { return (capacityAndFlags & 0x80000000) ? localData : heapData; }
};

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        Stop,
        Continue
    };
}


// BSTSmallArray<ObjectHandle, 16>.
struct HandleArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    // push_back: grows the array by one slot and stores the handle in it.
    void PushBack(const SubgraphIdentifier& handle)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(this);
        uint32_t index = AddUninitialized(allocator, Capacity(), sizeof(SubgraphIdentifier));
        if (index != (uint32_t)-1)
            new (&static_cast<SubgraphIdentifier*>(Data())[index]) SubgraphIdentifier(handle);
    }
};

struct TESRace
{
    uint8_t unk00[0x14];
    uint32_t iFormID;  // 0x14
};

struct BShkbAnimationGraph
{
    uint8_t unk000[0x3a0];
    void* pSwapData;  // 0x3a0
};

struct ResourceOwner
{
    uint8_t unk00[0x50];
    uint8_t data[8];  // 0x50
};

struct ResourceManager;

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* handle, BShkbAnimationGraph* object);
bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(ResourceManager* manager, uint32_t typeID, void* context, void* ownerData, void* arg4, bool flag,
                   SubgraphIdentifier* handle, void* arg7, void* arg8);

// Visitor state: what each object is checked against and where matches are collected.
struct ResourceCollector
{
    TESRace** prace;        // 0x00
    void* areRole;          // 0x08
    ResourceOwner* arActorC;   // 0x10
    void* arTargetA;            // 0x18
    bool* bfirstPersonGraph;          // 0x20
    void* graphName;            // 0x28
    void* animationPathA;            // 0x30
    HandleArray* arSubGraphIDA;   // 0x38

    BSContainer::ForEachResult BGSAnimationSystemUtils_lambda_c2df9635_operator_call(BShkbAnimationGraph* object);
};

// Collects the object's handle when it has a resource the manager accepts; marks the visit and goes on.
BSContainer::ForEachResult ResourceCollector::BGSAnimationSystemUtils_lambda_c2df9635_operator_call(BShkbAnimationGraph* arhkbAnimationGraph)
{
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier, arhkbAnimationGraph);
    if (arhkbAnimationGraph->pSwapData) {
        void* ownerData = arActorC ? arActorC->data : 0;
        uint32_t typeID = (*prace)->iFormID;
        if (BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, typeID, areRole, ownerData, arTargetA, *bfirstPersonGraph, &identifier, graphName, animationPathA))
            arSubGraphIDA->PushBack(identifier);
    }
    *bfirstPersonGraph = true;
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_c2df9635_operator_call

// @f4 0x140f93e30  game/ai/animation/BGSAnimationSystemUtils.cpp:854
namespace ns_StripPrefix {
// src: PC_PDB_2019 0x140f93e30


const char* BSstristr_BGSModelMaterialSwap(const char* string, const char* search);


struct BSStaticStringT_260
{
    char pMemberString[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticStringT_260() : pString(0), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }

    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* string, size_t maxLength);
};

void StripPrefix(BSStaticStringT_260& arFilePathString, const BSFixedString& arPrefixC)
{
    BSStaticStringT_260 snewKeyword;
    const char* empty = "";
    if ((arPrefixC.QLength()) && (arFilePathString.GetLength() > arPrefixC.QLength())) {
            const char* prefix = arPrefixC.QString();
            const char* found = BSstristr_BGSModelMaterialSwap(arFilePathString.c_str(), prefix);
            if (found)
            {
                const char* path = arFilePathString.c_str();
                snewKeyword.BSStringT_char_260_FixedLengthMemoryManagementPol_Set(
                    path + (found - arFilePathString.c_str()) + arPrefixC.QLength(), 0);
            }
        }
    if (snewKeyword.GetLength())
        arFilePathString.BSStringT_char_260_FixedLengthMemoryManagementPol_Set(snewKeyword.c_str(), 0);
    (void)empty;
}
}   // namespace ns_StripPrefix

// @f4 0x140f94a80  game/ai/animation/BGSAnimationSystemUtils.cpp:1033
namespace ns_RunActionOnActorHelper {

class BSStringPoolEntry;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSActionData
{
public:
    uint8_t data[0x28];
    BSFixedString actionName;
};

class TESActionData : public BGSActionData
{
};

struct BSAnimationGraphManager
{
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
};

struct RequestIdleFunctor
{
    BSFixedString EventName;
    BSFixedString AnimFilePath;
    BSAnimationGraphManager* spManager;
    bool bSuccess;
};

extern "C" uint32_t BSFixedString_QLength(const BSFixedString* str);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void RequestIdleFunctor_ctor(RequestIdleFunctor* request, const BSFixedString* key, const BSFixedString* tag, BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* manager);
extern "C" void BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(BSAnimationGraphManager* manager, const RequestIdleFunctor* request);

namespace
{
    // src: PC_PDB_2019 0x140f94a80
    bool RunActionOnActorHelper(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager, TESActionData& arActionData, BSFixedString const& arDynamicAnimationFilenameC)
    {
        bool result = false;
        if (aspManager.pPtr != 0)
        {
            if (BSFixedString_QLength(&arActionData.actionName) != 0)
            {
                if (BSFixedString_QLength(&arDynamicAnimationFilenameC) != 0)
                {
                    RequestIdleFunctor request;
                    RequestIdleFunctor_ctor(&request, &arActionData.actionName, &arDynamicAnimationFilenameC, &aspManager);
                    BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(aspManager.pPtr, &request);

                    BSAnimationGraphManager* object = request.spManager;
                    result = request.bSuccess;
                    if (object != 0)
                    {
                        if (_InterlockedDecrement(&object->uiRefCount) == 0)
                            delete object;
                    }
                    BSFixedString_dtor(&request.AnimFilePath);
                    BSFixedString_dtor(&request.EventName);
                }
                else if (BSFixedString_QLength(&arDynamicAnimationFilenameC) == 0)
                {
                    result = ((::TESActionData *)&arActionData)->DoIt();
                }
            }
        }
        return result;
    }
}
}   // namespace ns_RunActionOnActorHelper

// @f4 0x140f94b80  game/ai/animation/BGSAnimationSystemUtils.cpp:1199
namespace ns_BGSAnimationSystemUtils_lambda_b74c0df3_operator_call {
struct Arg1;
struct Object;
struct Type2_0;

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Object
{
	Type2_0* bshouldInitialize;
};

struct Type2_0
{
	unsigned char u0;
};

unsigned char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void*);

unsigned int BGSAnimationSystemUtils_lambda_b74c0df3_operator_call(Object* apThis, Arg1* arAnimationGraph)
{
	unsigned char k1c82 = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(&arAnimationGraph->k1c8);
	apThis->bshouldInitialize->u0 = (unsigned char)k1c82;
	return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_b74c0df3_operator_call

// @f4 0x140f94bb0  game/ai/animation/BGSAnimationSystemUtils.cpp:1261
struct GetReferenceTransformFromContext_Info {
    char unknown0[0x3c];
    float m_fScale;
};

class GetReferenceTransformFromContext_Reference {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void Slot08C();
    virtual void Slot08D();
    virtual void Slot08E();
    virtual void Slot08F();
    virtual void Slot090();
    virtual void Slot091();
    virtual void GetPhysicsTransform(GetReferenceTransformFromContext_Info* info);

    char unknown8[0x12];
    uint8_t cFormType;
};

struct GetReferenceTransformFromContext_Node {
    char unknown0[0x380];
    GetReferenceTransformFromContext_Reference* reference;
};

struct GetReferenceTransformFromContext_Holder {
    char unknown0[0x30];
    GetReferenceTransformFromContext_Node* m_userData;
};

struct GetReferenceTransformFromContext_Owner {
    char unknown0[0x80];
    GetReferenceTransformFromContext_Holder* m_behaviorGraph;
};

struct GetReferenceTransformFromContext_Source {
    GetReferenceTransformFromContext_Owner* m_character;
    GetReferenceTransformFromContext_Holder* m_rootBehavior;

    bool GetReferenceTransformFromContext(void* output);
};

void Actor_GetActorTransform(GetReferenceTransformFromContext_Reference* reference, GetReferenceTransformFromContext_Info* info);
void NI2HKNS(void* output, GetReferenceTransformFromContext_Info* info);


// Builds the info for the source's reference and copies it to the output; false when no reference is available.
bool GetReferenceTransformFromContext_Source::GetReferenceTransformFromContext(void* output)
{
    GetReferenceTransformFromContext_Holder* prootBehavior = m_rootBehavior;
    if (!prootBehavior) {
        prootBehavior = m_character->m_behaviorGraph;
    }
    if (prootBehavior && prootBehavior->m_userData) {
        GetReferenceTransformFromContext_Reference* pref = prootBehavior->m_userData->reference;
        if (pref) {
            GetReferenceTransformFromContext_Info info;
            info.m_fScale = 1.0f;
            GetReferenceTransformFromContext_Reference* pactor = pref->cFormType == 0x41 ? pref : 0;
            if (pactor) {
                Actor_GetActorTransform(pactor, &info);
                NI2HKNS(output, &info);
                return true;
            }
            pref->GetPhysicsTransform(&info);
            NI2HKNS(output, &info);
            return true;
        }
    }
    return false;
}

// @f4 0x140f94c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSystemUtils_lambda_1e8539ca_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSAnimationSystemUtils_lambda_1e8539ca_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_1e8539ca_operator_call

// @f4 0x140f94cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAnimationSystemUtils_lambda_6c67acd5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSAnimationSystemUtils_lambda_6c67acd5_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_6c67acd5_operator_call

// @f4 0x140f94d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSystemUtils_lambda_cbe5b994_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSystemUtils_lambda_cbe5b994_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimationSystemUtils_lambda_cbe5b994_operator_call

// @f4 0x140f94dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSystemUtils_lambda_cbe5b994_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAnimationSystemUtils_lambda_cbe5b994_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAnimationSystemUtils_lambda_cbe5b994_helper_func_cdecl

// @f4 0x140f94e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSystemUtils_lambda_8e3da3d6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAnimationSystemUtils_lambda_8e3da3d6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_8e3da3d6_operator_call

// @f4 0x140f94e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAnimationSystemUtils_lambda_8e3da3d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSAnimationSystemUtils_lambda_8e3da3d6_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_8e3da3d6_helper_func_cdecl

// @f4 0x140f94ee0  game/ai/AIProcess.h:1441
namespace ns_BGSAnimationSystemUtils_lambda_d422b52e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSAnimationSystemUtils_lambda_d422b52e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_d422b52e_operator_call

// @f4 0x140f94f20  game/ai/AIProcess.h:1453
namespace ns_BGSAnimationSystemUtils_lambda_e679f392_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSAnimationSystemUtils_lambda_e679f392_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_e679f392_operator_call

// @f4 0x140f94f50  game/ai/animation/BGSAnimationSystemUtils.cpp:603
namespace ns_BGSAnimationSystemUtils_lambda_cb91ed30_operator_call {
struct BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier;
struct Object;

struct Member10_Arg1
{
	char ulIdentifier[0x8];
};

struct BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier
{
	char pad00[0x8];
	unsigned char First_Second;
	char pad09[0x7];
	Member10_Arg1 Second;
};

struct Object
{
	unsigned __int64 arMiddleHighProcess;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier*, unsigned int, void*);

unsigned int BGSAnimationSystemUtils_lambda_cb91ed30_operator_call(Object* apThis, BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier* arIdleManagerRoot)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->arMiddleHighProcess, arIdleManagerRoot, arIdleManagerRoot->First_Second, &arIdleManagerRoot->Second);
	return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_cb91ed30_operator_call

// @f4 0x140f94f90  game/ai/animation/BGSAnimationSystemUtils.cpp:603
namespace ns_BGSAnimationSystemUtils_lambda_34fecfe6_operator_call {
struct BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier;
struct Object;

struct Member10_Arg1
{
	char ulIdentifier[0x8];
};

struct BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier
{
	char pad00[0x8];
	unsigned char First_Second;
	char pad09[0x7];
	Member10_Arg1 Second;
};

struct Object
{
	unsigned __int64 arMiddleHighProcess;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier*, unsigned int, void*);

unsigned int BGSAnimationSystemUtils_lambda_34fecfe6_operator_call(Object* apThis, BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier* arIdleManagerRoot)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->arMiddleHighProcess, arIdleManagerRoot, arIdleManagerRoot->First_Second, &arIdleManagerRoot->Second);
	return BSContainer::Continue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_34fecfe6_operator_call

// @f4 0x140f94fe0  game/ai/AIProcess.h:1441
namespace ns_BGSAnimationSystemUtils_lambda_3d08b840_operator_call {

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

uint32_t BGSAnimationSystemUtils_lambda_3d08b840_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_3d08b840_operator_call

// @f4 0x140f95010  game/ai/animation/BGSAnimationSystemUtils.cpp:601
namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc(uint64_t *arIdleManagerRoots,uint64_t arMiddleHighProcess)
{
  uint64_t value1;
  uint64_t value2;
  int value3;
  uint64_t value4;

  value2 = *arIdleManagerRoots;
  value3 = (int)arIdleManagerRoots[6];
  value1 = value2 + 0x300;
  value4 = arIdleManagerRoots[5];
  while (value3 != 0) {
    value3 = value3 + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(arMiddleHighProcess), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return;
}
}   // namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc

// @f4 0x140f950b0  game/ai/animation/BGSAnimationSystemUtils.cpp:601
namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct BSTObjectArena_Page {
    Elem18 cBuffer[0x20];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    uint8_t unk00[8];
    BSTObjectArena_Page* pHead;
    uint8_t unk10[0x20];
    Elem18* pCurrHeadPos;
    uint32_t Size;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

void target(BSTObjectArena* arIdleManagerRoots, void* arMiddleHighProcess) {
    BSTObjectArena_Page* chunk = arIdleManagerRoots->pHead;
    uint32_t rem = arIdleManagerRoots->Size;
    Elem18* cur = arIdleManagerRoots->pCurrHeadPos;
    Elem18* end = (Elem18*)((char*)chunk + 0x300);
    while (rem) {
        --rem;
        AIProcess_AddSubGraphIdleManagerRoot(arMiddleHighProcess, cur, cur->flag08, &cur->val10);
        ++cur;
        if (cur >= end) {
            chunk = chunk->pNext;
            if (chunk) {
                cur = chunk->cBuffer;
                end = (Elem18*)((char*)chunk + 0x300);
            }
        }
    }
}
}   // namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc

// @f4 0x140f95160  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_short_BGSAnimationSystemUtils {
// BSCRC32_CRC_short_BGSAnimationSystemUtils: combines this 16-bit id with a value into a 32-bit key.

struct CombinedKey
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(CombinedKey* a_out, unsigned short a_id, unsigned int a_value);

struct ShortId
{
    unsigned int BSCRC32_CRC_short_BGSAnimationSystemUtils(unsigned int a_value) const;

    unsigned short id;
};

unsigned int ShortId::BSCRC32_CRC_short_BGSAnimationSystemUtils(unsigned int aInitialValue) const
{
    CombinedKey key;
    BSCRC32_GenerateCRC_2(&key, id, aInitialValue);
    return key.value;
}
}   // namespace ns_BSCRC32_CRC_short_BGSAnimationSystemUtils

// @f4 0x140f95180  bscore/BSCRC32.h:79
namespace ns_BSCRC32_CRC_short_BSIntToType {
// BSCRC32_CRC_short_BSIntToType: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t BSCRC32_CRC_short_BSIntToType(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::BSCRC32_CRC_short_BSIntToType(uint32_t aInitialValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, value, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_short_BSIntToType

// @f4 0x140f951a0  bscore/BSTObjectArena.h:299
namespace ns_BSTObjectArena_CopyTo_BSTTuple {
extern FixedString *BSFixedString_ctor_2(FixedString *, const FixedString &) throw();
extern void BSFixedString_dtor(FixedString *) throw();
struct Entry {
  FixedString name;
  unsigned char kind;
  void *payload;
  Entry(const Entry &other) {
    BSFixedString_ctor_2(&name, other.name);
    kind = other.kind;
    payload = other.payload;
  }
  ~Entry() { BSFixedString_dtor(&name); }
};

struct BSTObjectArena_Page {
  Entry cBuffer[32];
  BSTObjectArena_Page *pNext;
};

struct QueueIterator {
  Entry *entry;
  BSTObjectArena_Page *block;
  QueueIterator(Entry *p, BSTObjectArena_Page *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->cBuffer + 32) {
      block = block->pNext;
      if (block)
        entry = block->cBuffer;
    }
  }
};

struct BSTObjectArena {
  BSTObjectArena_Page *pHead, **ppTail, *pCurr, *pAvail;
  Entry *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  void recycle() {
    BSTObjectArena_Page *next = pHead->pNext;
    if (pHead == pCurr) {
      pCurrAddPos = 0;
      pCurrHeadPos = 0;
      ppTail = &pHead;
      pCurr = 0;
    } else {
      pCurrHeadPos = next->cBuffer;
    }
    pHead->pNext = pAvail;
    BSTObjectArena_Page *old = pHead;
    pHead = next;
    pAvail = old;
  }

  QueueIterator end() const {
    Entry *limit = pCurrAddPos;
    if (pCurr && limit >= pCurr->cBuffer + 32 && pCurr->pNext)
      limit = pCurr->pNext->cBuffer;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : QueueIterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};

extern BSTObjectArena_Page *BSTObjectArenaHeapAlloc_Allocate(BSTObjectArena *, unsigned);

struct SourceQueue { void *allocator; BSTObjectArena entries; };

void BSTObjectArena_CopyTo_BSTTuple(const SourceQueue &source, BSTObjectArena &arDestObjectArena) {
  while (arDestObjectArena.Size) {
    arDestObjectArena.pCurrHeadPos->~Entry();
    if (++arDestObjectArena.pCurrHeadPos >= arDestObjectArena.pHead->cBuffer + 32)
      arDestObjectArena.recycle();
    --arDestObjectArena.Size;
  }
  while (arDestObjectArena.pHead)
    arDestObjectArena.recycle();
  arDestObjectArena.ppTail = &arDestObjectArena.pHead;
  arDestObjectArena.pCurr = 0;
  arDestObjectArena.pCurrAddPos = 0;
  arDestObjectArena.pCurrHeadPos = 0;
  QueueIterator it = source.entries.begin();
  QueueIterator end = source.entries.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!arDestObjectArena.pCurr ||
        arDestObjectArena.pCurrAddPos == arDestObjectArena.pCurr->cBuffer + 32) {
      BSTObjectArena_Page *block = arDestObjectArena.pAvail;
      if (block)
        arDestObjectArena.pAvail = block->pNext;
      else
        block = BSTObjectArenaHeapAlloc_Allocate(&arDestObjectArena, sizeof(BSTObjectArena_Page));
      if (block) {
        block->pNext = 0;
        *arDestObjectArena.ppTail = block;
        arDestObjectArena.ppTail = &block->pNext;
      } else {
        block = 0;
      }
      arDestObjectArena.pCurr = block;
      arDestObjectArena.pCurrAddPos = reinterpret_cast<Entry *>(block);
      if (!arDestObjectArena.pCurrHeadPos)
        arDestObjectArena.pCurrHeadPos = arDestObjectArena.pCurrAddPos;
    }
    ++arDestObjectArena.Size;
    new (arDestObjectArena.pCurrAddPos++) Entry(*it.entry);
  }
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTTuple

// @f4 0x140f953e0  bscore/BSTArray.inl:208
namespace ns_BSTArray_CopyTo_BSFixedString_8 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;   // 00
};


// src: PC_PDB_2019 (BSTObjectArena<T,Allocator,PAGE_SIZE>): a list of pages of PAGE_SIZE objects; emptied pages go
// to the pAvail list for reuse.
template <class T, class Allocator, unsigned int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[PAGE_SIZE];   // 000
        Page* pNext;          // PAGE_SIZE * sizeof(T)
    };

    void FreeHeadPage()
    {
        Page* pNextPage = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNextPage;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = pNextPage;
    }

    void PopFront()
    {
        ((T*)pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= (char*)(pHead->Items + PAGE_SIZE))
            FreeHeadPage();
        --Size;
    }

    __forceinline void Clear()
    {
        while (Size)
            PopFront();
        while (pHead)
            FreeHeadPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: RTTI (class key)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity;   // 00
    void* pData;               // 08
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const;
};

// src: PC_PDB_2019 0x140f953e0
// Empties the arena, then appends every element of the array to it.
template <class T, class Allocator>
template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
bool BSTArray<T, Allocator>::CopyTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const
{
    arDestObjectArena.Clear();
    return AppendTo(arDestObjectArena);
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const;
}   // namespace ns_BSTArray_CopyTo_BSFixedString_8

// @f4 0x140f954e0  bscore/bstarrayalg.h:197
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_BGSBehaviorRootData_lambda_ed189eb0_BSScrapArrayAllocator_bool(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t isize = object->count;
    int result = -1;
    for (; startIndex < isize; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}

// @f4 0x140f95770  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_34fecfe6 {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTObjectArena_ForEach_SubgraphIdentifier(int64_t self,uint64_t *aFunctor)
{
  uint64_t value1;
  uint64_t value2;
  unsigned int uinumObj;
  uint64_t value4;

  value2 = *(uint64_t *)(self + 8);
  uinumObj = *(int *)(self + 0x38);
  value4 = *(uint64_t *)(self + 0x30);
  value1 = value2 + 0x300;
  while (uinumObj != 0) {
    uinumObj = uinumObj + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(*aFunctor), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_34fecfe6

// @f4 0x140f95810  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_cb91ed30 {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct BSTObjectArena_Page {
    Elem18 cBuffer[0x20];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    uint8_t unk08[0x20];
    Elem18* pCurrHeadPos;
    uint32_t Size;
};

struct Ctx {
    void* arMiddleHighProcess;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

// src: PC_PDB_2019 0x140f95810
uint32_t target(BSTObjectArena* it, Ctx* aFunctor) {
    BSTObjectArena_Page* pcurr = it->pHead;
    uint32_t uinumObj = it->Size;
    Elem18* pobj = it->pCurrHeadPos;
    Elem18* pend = (Elem18*)((char*)pcurr + 0x300);
    while (uinumObj) {
        --uinumObj;
        AIProcess_AddSubGraphIdleManagerRoot(aFunctor->arMiddleHighProcess, pobj, pobj->flag08, &pobj->val10);
        ++pobj;
        if (pobj >= pend) {
            pcurr = pcurr->pNext;
            if (pcurr) {
                pobj = pcurr->cBuffer;
                pend = (Elem18*)((char*)pcurr + 0x300);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_cb91ed30

// @f4 0x140f95b30  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(BSAnimationGraphManager* owner, void** arFunctorC)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t uigraph = 0; uigraph < owner->spGraphA_iSize; ++uigraph)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[uigraph];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_operator_call(*arFunctorC, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena

// @f4 0x140f95c50  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray(BSAnimationGraphManager* owner, void** arFunctorC)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t uigraph = 0; uigraph < owner->spGraphA_iSize; ++uigraph)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[uigraph];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(*arFunctorC, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray

// @f4 0x140f95d70  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorLoadingFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(BSAnimationGraphManager* owner, void** arFunctorC)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t uigraph = 0; uigraph < owner->spGraphA_iSize; ++uigraph)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[uigraph];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorLoadingFunctor_operator_call(*arFunctorC, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor

// @f4 0x140f95e90  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils

// @f4 0x140f95fb0  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int BGSAnimationSystemUtils_lambda_c2acaa92_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92(BSAnimationGraphManager* owner, void** arFunctorC)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92 guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t uigraph = 0; uigraph < owner->spGraphA_iSize; ++uigraph)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[uigraph];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = BGSAnimationSystemUtils_lambda_c2acaa92_operator_call(*arFunctorC, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2acaa92

// @f4 0x140f960d0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int BGSAnimationSystemUtils_lambda_c2df9635_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock slUpdateLock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635 guard(&owner->slUpdateLock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = BGSAnimationSystemUtils_lambda_c2df9635_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635

// @f4 0x140f96260  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSResponse {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;  // 00
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Smart pointer that releases its object when the last reference goes away.
struct BSTSmartPointer
{
    RefCountedObject* pPtr;

    ~BSTSmartPointer()
    {
        RefCountedObject* current = pPtr;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct BSTScatterTableEntry
{
    BSFixedString Key;    // 00
    BSTSmartPointer Value;  // 08
    BSTScatterTableEntry* pNext;      // 10
};

typedef void (*HashEntryVisitor)(BSTScatterTableEntry* entry, BSTSmartPointer* value);

// String-keyed hash table of reference-counted objects.
struct BSTScatterTableBase
{
    uint32_t pad00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C
    BSTScatterTableEntry* pTerminator;  // 10
    uint64_t pad18;       // 18
    BSTScatterTableEntry* pTable;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_BSResponse(BSTScatterTableBase* table, HashEntryVisitor aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(pentry, &pentry->Value);
                RefCountedObject* object = pentry->Value.pPtr;
                pentry->pNext = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                pentry->Key.~BSFixedString();
            }
            ++pentry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* storage = table->pTable;
            GetMemoryManager().Deallocate(storage, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSResponse

// @f4 0x140f96350  game/ai/animation/BGSAnimationSystemUtils.cpp:679
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSTObjectArenaScrapAlloc_SubGraphData {
struct SubGraphData;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned ChunkSize> class BSTObjectArena {
public:
    bool empty() const { return Size == 0; }

private:
    char beforeSize[0x38];
    uint32_t Size;
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphDataArena;
typedef BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> SubgraphHandleArena;

class TESRace;

class Actor {
public:
    TESRace* GetRace() const
    {
        return dispatch->getRace(this);
    }

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    struct Dispatch {
        const void* precedingEntries[145];
        TESRace* (*getRace)(const Actor*);
    };

    const Dispatch* dispatch;
    char beforeCurrentProcess[0x300 - sizeof(const Dispatch*)];
    AIProcess* pCurrentProcess;
};

enum IO_TASK_PRIORITY;
class BSAnimationGraphManager;

namespace BGSAnimationSystemUtils {
    template <class Handles>
    bool RequestAnimationSubGraph(const Actor& actor, const BSAnimationGraphManager& manager,
        const SubgraphDataArena& subgraphs, const IO_TASK_PRIORITY& priority, Handles& handles);
}

struct SubgraphRequest {
    const SubgraphDataArena& subgraphs;
    AIProcess* process;
    SubgraphHandleArena& handles;
    IO_TASK_PRIORITY priority;
    bool visitedGraph;
    bool attachedSubgraph;
};

struct SubgraphGraphVisitor {
    SubgraphRequest& request;
};

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(const BSAnimationGraphManager* manager, const SubgraphGraphVisitor& visitor);

// src: PC_PDB_2019 0x140f96350
template <>
bool BGSAnimationSystemUtils::RequestAnimationSubGraph<SubgraphHandleArena>(const Actor& actor,
    const BSAnimationGraphManager& manager, const SubgraphDataArena& subgraphs,
    const IO_TASK_PRIORITY& priority, SubgraphHandleArena& handles)
{
    if (!actor.GetRace() || subgraphs.empty())
        return false;

    SubgraphRequest request = { subgraphs, actor.GetCurrentProcess(), handles, priority, false, false };
    const SubgraphGraphVisitor visitor = { request };
    BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(&manager, visitor);
    return request.attachedSubgraph;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSTObjectArenaScrapAlloc_SubGraphData

// @f4 0x140f963f0  game/ai/animation/BGSAnimationSystemUtils.cpp:679
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData_BSTObjectArenaScrapAlloc {
struct BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32
{
	uint8_t  unk00[0x38];
	uint32_t Size;  // 38
};

struct SearchContext
{
	BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32* rDataToLoadA;     // 00
	void*       pProcess;    // 08
	void*       rLoadedHandleA;    // 10
	uint32_t    ePriorityC;   // 18
	bool        bFirst;  // 1C
	bool        bSuccess;    // 1D
};

struct SearchFunctor
{
	SearchContext* rFunctor;
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray(void* a_root, SearchFunctor& a_functor);

class AIProcess;
class Actor
{
public:
	virtual void Unk000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk005();
	virtual void Unk006();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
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
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void Unk032();
	virtual void Unk033();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void Unk070();
	virtual void Unk071();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void* GetVisualsRace();  // 488

	bool BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData(void* a_root, BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32* a_list, const uint32_t* a_handle, void* a_extra);

	uint8_t unk008[0x2F8];
	AIProcess*   pCurrentProcess;  // 300
};

bool Actor::BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData(void* arAnimationGraphManagerC, BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32* arSubgraphAC, const uint32_t* arePriorityC, void* arSubGraphHandleA)
{
	if (!GetVisualsRace() || !arSubgraphAC->Size)
		return false;
	SearchContext myloader = { arSubgraphAC, pCurrentProcess, arSubGraphHandleA, *arePriorityC, false, false };
	SearchFunctor functor = { &myloader };
	BSAnimationGraphManager_ForEachAnimationGraph_BSTSmallArray(arAnimationGraphManagerC, functor);
	return myloader.bSuccess;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData_BSTObjectArenaScrapAlloc

// @f4 0x140f966d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_bool_SubgraphIdentifier {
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

void* BSTObjectArena_ctor_bool_SubgraphIdentifier(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_bool_SubgraphIdentifier

// @f4 0x140f96710  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140f96750  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140f96a30  bscore/bsttuple.h:35
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils {
void BSFixedString_ctor_3(void* dest, const void* source); // copies a fixed string

// src: reasoned
struct BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier
{
    BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier(const BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier& other);

    uint8_t First_First[8]; // 0x00
    bool    First_Second;    // 0x08
    void*   Second;    // 0x10
};

// Copy constructor.
BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier::BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier(const BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier& amOtherPair)
{
    BSFixedString_ctor_3(First_First, amOtherPair.First_First);
    First_Second = amOtherPair.First_Second;
    Second = amOtherPair.Second;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils

// @f4 0x140f96a70  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_2 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint8_t First_Second;
    uint64_t Second;
};

extern "C" BSFixedString* BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils(BSFixedString* self, const BSFixedString* arOtherPair)
{
    BSFixedString_ctor_2(self, arOtherPair);
    self->First_Second = arOtherPair->First_Second;
    self->Second = arOtherPair->Second;
    return self;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_2

// @f4 0x140f96ab0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_3 {
struct Part
{
    void* pData;
};

Part* BSFixedString_ctor_2(Part* self, const Part* src);

struct Entry
{
    Part name;    // 0x00
    uint8_t flag;           // 0x08
    uint64_t value;         // 0x10
};

Entry* BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_2(Entry* self, const Entry* arFirst, const SubgraphIdentifier* arSecond)
{
    BSFixedString_ctor_2(&self->name, &arFirst->name);
    self->flag = arFirst->flag;
    self->value = arSecond->ulIdentifier;
    return self;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_3

// @f4 0x140f96af0  bscore/bsttuple.h:35
extern "C" {
    void BSFixedString_ctor_3(void* self);
}

struct TargetObject {
    uint64_t First;
    uint8_t Second;
};

struct SourceObject {
    uint64_t First;
    uint8_t Second;
};

TargetObject* BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils(TargetObject* self, SourceObject* amOtherPair) {
    BSFixedString_ctor_3(self);
    uint8_t val = amOtherPair->Second;
    self->Second = val;
    return self;
}

// @f4 0x140f96b20  bscore/bsttuple.h:31
uint64_t BSFixedString_ctor_2();

uint64_t BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_2(uint64_t self, uint64_t arOtherPair)
{
    BSFixedString_ctor_2();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arOtherPair + 0x8);
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return self;
}

// @f4 0x140f96b50  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_3 {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_3(BSFixedString* self, void* arFirst, const BSFixedString* arSecond) {
    BSFixedString_ctor_2(self);
    uint8_t val = static_cast<uint8_t>(arSecond->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_3

// @f4 0x140f96c80  bsanimation/BSAnimationGraphEvent.h:40
namespace ns_BSAnimationGraphEvent_ctor_BGSAnimationSystemUtils {
struct BSAnimationGraphEvent { __int64 uiHolderIDC; BSFixedString TagC; BSFixedString PayloadC; };   // the members used here

uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

BSAnimationGraphEvent* BSAnimationGraphEvent_ctor(BSAnimationGraphEvent* self, uint64_t arTagC, uint64_t arPayloadC, __int64 auiHolderIDC)
{
    self->uiHolderIDC = auiHolderIDC;
    BSFixedString_ctor_2((reinterpret_cast<uint64_t>(&self->TagC)), arTagC);
    BSFixedString_ctor_2(reinterpret_cast<uint64_t>(&self->PayloadC), arPayloadC);
    return self;
}
}   // namespace ns_BSAnimationGraphEvent_ctor_BGSAnimationSystemUtils

// @f4 0x140f96cc0  game/ai/animation/BGSAnimationSystemUtils.cpp:73
namespace ns_BSRagdollDriverInterface_ctor {
// The limb IK modifier utility's virtual table.
extern const void* const BSRagdollDriverInterface_vftable[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;

void BSIRagdollDriverSingleton_ctor(UtilityBase* base);

LimbIKUtility* BSRagdollDriverInterface_ctor(LimbIKUtility* object)
{
    BSIRagdollDriverSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = part ? (LimbIKUtility*)(part - 1) : 0;
    object->base.vtable = BSRagdollDriverInterface_vftable;
    return object;
}
}   // namespace ns_BSRagdollDriverInterface_ctor

// @f4 0x140f96e60  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSTTuple_BSFixedString_bool_SubgraphIdentifier {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t pad08[2]; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item cBuffer[32]; Page* pNext; };
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; Item* pCurrAddPos; Item* pCurrHeadPos; uint32_t Size;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); pHead = next;
    }
    ~BSTObjectArena();
};

// Destroys remaining items and releases active and free-list pages.
// src: PDB 1.10.155 (name)
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) { pCurrHeadPos->~Item(); Page* cur = pHead; ++pCurrHeadPos; if (pCurrHeadPos >= &cur->cBuffer[32]) PopFrontPage(cur, cur->pNext); --Size; }
    while (pHead != NULL) { PopFrontPage(pHead, pHead->pNext); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    while (pAvail != NULL) { Page* next = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSTTuple_BSFixedString_bool_SubgraphIdentifier

// @f4 0x140f96f80  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* pData; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint64_t pad[2]; };
struct Page { Item cBuffer[32]; Page* pNext; };
struct BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; Item* pCurrAddPos; Item* pCurrHeadPos; uint32_t Size;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); pHead = next;
    }
    ~BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32::~BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32() {
    while (Size != 0) { pCurrHeadPos->~Item(); Page* cur = pHead; ++pCurrHeadPos; if (pCurrHeadPos >= &cur->cBuffer[32]) PopFrontPage(cur, cur->pNext); --Size; }
    while (pHead != NULL) { PopFrontPage(pHead, pHead->pNext); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    while (pAvail != NULL) { Page* next = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140f970b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140f971d0
namespace ns_BSTObjectDictionary_dtor_BSResponse {
extern "C" void BSTScatterTableBase_KillTable_BSResponse(void* self, const void* param, uint8_t flag);
extern "C" void* PreloadResponsesInitializationPolicy_vftable;
extern "C" void* ResponseDefinitionMissPolicy_vftable;
extern "C" void* BSTScatterTableKernel_NoOpFunctor_BSResponse;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BSResponse;

extern "C" void BSTObjectDictionary_dtor_BSResponse(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_KillTable_BSResponse(p + 0x20, &BSTScatterTableKernel_NoOpFunctor_BSResponse, 1);
    *reinterpret_cast<void**>(p + 8) = &PreloadResponsesInitializationPolicy_vftable;
    *reinterpret_cast<void**>(p) = &ResponseDefinitionMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_BSResponse = 0;
}
}   // namespace ns_BSTObjectDictionary_dtor_BSResponse

// @f4 0x140f97220
namespace ns_BSTObjectDictionary_dtor_IHandlerFunctor {
struct HandlerFunctor;
struct CreatorFactory;

struct HandlerEntryTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct HandlerRegistry
{
    const void* const* missPolicyVtable;
    const void* const* initializationPolicyVtable;
    CreatorFactory* factory;
    void* policyContext;
    HandlerEntryTable entries;
};

typedef void (*EntryCleanup)(const char* const& name, HandlerFunctor*& handler);

extern const void* const HandlerCreationMissPolicy_vftable[];
extern const void* const NoInitializationPolicy_vftable[];
extern HandlerRegistry* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;

void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor(const char* const& name, HandlerFunctor*& handler);
void BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(HandlerEntryTable* table, EntryCleanup cleanup, bool releaseStorage);

void BSTObjectDictionary_dtor_IHandlerFunctor(HandlerRegistry* registry)
{
    BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&registry->entries, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, true);
    registry->initializationPolicyVtable = NoInitializationPolicy_vftable;
    registry->missPolicyVtable = HandlerCreationMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_IHandlerFunctor = 0;
}
}   // namespace ns_BSTObjectDictionary_dtor_IHandlerFunctor

// @f4 0x140f97290  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSResponse {
struct RefCounted
{
	virtual ~RefCounted();
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableEntry_dtor_BSResponse(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		delete pObject;
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSResponse

// @f4 0x140f974b0  game/ai/animation/BGSAnimationSystemUtils.cpp:627
namespace ns_SubgraphDataLoadingFunctor_operator_call {
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

  void *Reserve() throw();
  void push(const T &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;

struct SubgraphHandle {
  uint64_t ulHandle;
  SubgraphHandle() throw() { SubgraphHandle_ctor_BSSubGraphDataTypes(); }
  void SubgraphHandle_ctor_BSSubGraphDataTypes() throw();
};
struct SubgraphIdentifier {
  uint64_t ulIdentifier;
  SubgraphIdentifier() throw() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(); }
  void SubgraphIdentifier_ctor_BSSubGraphDataTypes() throw();
};
template <class T>
struct SubGraphArray : BSTArray<T, BSTSmallArrayHeapAllocator<8>> {};
struct SubGraphData {
  SubgraphIdentifier Identifier;
  SubGraphArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SubGraphArray<BSFixedString> AnimationPathA;
  unsigned eRole;
  BSFixedString GraphName;
  unsigned uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>
    SubGraphArena;
class BShkbAnimationGraph {
public:
  char graphState[0x3a0];
  BShkbAnimationGraphSwapData* pSwapData;
};
class AIProcess {
public:
  bool AddSubGraphIdleManagerRoot(const BSFixedString &, bool,
                                  const SubgraphIdentifier &) throw();
};
enum IO_TASK_PRIORITY { priorityNormal };
class BSBehaviorGraphSwapSingleton {
public:
  bool InitializeSubGraph(BShkbAnimationGraph &, const BSFixedString &,
                          const FilenameArena &, const FilenameArena &,
                          const IO_TASK_PRIORITY &, SubgraphHandle &) throw();
};
extern BSBehaviorGraphSwapSingleton *BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &,
                                   SubgraphIdentifier &) throw();
}
extern bool BSTArray_CopyTo_BSFixedString_8(const SubGraphArray<BSFixedString> *,
                          FilenameArena &) throw();
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
template <class Arena> struct SubgraphDataLoadingFunctor {
  const SubGraphArena &subgraphs;
  AIProcess *process;
  Arena &handles;
  IO_TASK_PRIORITY priority;
  bool first, loaded;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140f974b0
template <class Arena>
BSContainer::ForEachResult SubgraphDataLoadingFunctor<Arena>::operator()(
    BShkbAnimationGraph &arAnimGraph) {
  if (arAnimGraph.pSwapData) {
    for (const auto &graph : subgraphs) {
      SubgraphHandle subgraphHandle;
      FilenameArena unusedDynamicAnimationsToLoadA;
      if (graph.bFirst == first) {
        FilenameArena animationPathA;
        BSTArray_CopyTo_BSFixedString_8(&graph.AnimationPathA, animationPathA);
        if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->InitializeSubGraph(
                arAnimGraph, graph.GraphName, animationPathA,
                unusedDynamicAnimationsToLoadA, priority, subgraphHandle)) {
          loaded = true;
          handles.push(subgraphHandle);
          if (process) {
            SubgraphIdentifier identifierForProcess;
            BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(
                subgraphHandle, identifierForProcess);
            process->AddSubGraphIdleManagerRoot(graph.GraphName, first,
                                                identifierForProcess);
          }
        }
      }
    }
  }
  first = true;
  return BSContainer::Continue;
}
template BSContainer::ForEachResult SubgraphDataLoadingFunctor<
    BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc,
                   32>>::operator()(BShkbAnimationGraph &);
} // namespace
}   // namespace ns_SubgraphDataLoadingFunctor_operator_call

// @f4 0x140f979b0  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTObjectArena {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_operator_call(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTObjectArena(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_operator_call(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTObjectArena

// @f4 0x140f97a10  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTSmallArray {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTSmallArray(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BSTSmallArray

// @f4 0x140f97a70  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadingFunctor {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorLoadingFunctor_operator_call(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadingFunctor(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorLoadingFunctor_operator_call(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadingFunctor

// @f4 0x140f97ad0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils

// @f4 0x140f97b30  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call {
struct ActionString;
struct Graph {
    char pad[0x1c8];
    char character[8];
};
struct BSTSmartPointer_BShkbAnimationGraph {
    Graph* pPtr;
};

extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(Graph*);
extern "C" ActionString* BShkbAnimationGraph_GetProjectNameImpl(Graph*);
extern "C" bool BShkbUtils_GetActiveDynamicIdlesForCharacter(void*, void*);
extern "C" void BSFixedString_operator_assign(void*, ActionString*);
extern void* BShkbAnimationGraph_GraphTypeName;

struct Captures {
    void* projectName;
    void* dynamicFilenameA;
};

struct Functor {
    Captures* rFunctor;
    int operator()(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const;
};

// src: PC_PDB_2019 0x140f97b30
int Functor::operator()(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const
{
    int result = 1;
    if (aspGraph.pPtr) {
        void* r8 = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr);
        void* rax = BShkbAnimationGraph_GraphTypeName;
        if (*(void**)r8 == rax) {
            Graph* graph = aspGraph.pPtr;
            Captures* captures = rFunctor;
            BSFixedString_operator_assign(captures->projectName, BShkbAnimationGraph_GetProjectNameImpl(graph));
            BShkbUtils_GetActiveDynamicIdlesForCharacter((char*)graph + 0x1c8, captures->dynamicFilenameA);
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call

// @f4 0x140f97bb0  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call {
struct lambda_b74c0df3 { bool* bshouldInitialize; };   // the members used here
struct VisithkbGraphFunctor { lambda_b74c0df3* rFunctor; };   // the members used here

extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* self);
extern "C" char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void* self);
extern "C" void* BShkbAnimationGraph_GraphTypeName;

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call(VisithkbGraphFunctor* self, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    void* p = aspGraph->pPtr;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*reinterpret_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = aspGraph->pPtr;
            lambda_b74c0df3* b = self->rFunctor;
            char result = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(reinterpret_cast<uint8_t*>(a) + 0x1C8);
            *reinterpret_cast<char*>(b->bshouldInitialize) = result;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call

// @f4 0x140f97c00  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int BGSAnimationSystemUtils_lambda_c2acaa92_operator_call(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = BGSAnimationSystemUtils_lambda_c2acaa92_operator_call(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call

// @f4 0x140f97c60  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call {
struct BSFixedString
{
    void* pData;  // 00
};

struct UnkOwner
{
    void* rFunctor;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

BSFixedString* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int BGSAnimationSystemUtils_lambda_c2df9635_operator_call(void* handler, void* object, BSFixedString* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call(UnkOwner* owner, layout::BSTSmartPointer_BShkbAnimationGraph* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr)
    {
        BSFixedString* typed = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        if (typed->pData == BShkbAnimationGraph_GraphTypeName)
        {
            result = BGSAnimationSystemUtils_lambda_c2df9635_operator_call(owner->rFunctor, aspGraph->pPtr, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call

// @f4 0x140f97fb0  game/ai/animation/BGSAnimationSystemUtils.cpp:813
namespace ns_SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils {
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator() (src: PC_PDB_2019 0x140f97fb0), bound by address
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

struct SubgraphIdentifier
{
    void SubgraphIdentifier_ctor_BSSubGraphDataTypes(); // SubgraphIdentifier::SubgraphIdentifier
    unsigned __int64 ulIdentifier;
};

class BShkbAnimationGraph;
class BSBehaviorGraphSwapSingleton
{
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& arGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, bool abFlag);
};
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton; // BSBehaviorGraphSwapSingleton::pinstance

class AIProcess
{
public:
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier);
};
class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;   // +0x300
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? cBuffer : pHeap; }
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union { void* pHeap; char cBuffer[N]; };
};

template <class T, class A> class HandleArray : public A, public BSTArrayBase
{
public:
    T* Data() { return (T*)A::GetData(); }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = size - auiIndex - auiCount;
        unsigned int uiMove = auiCount;
        if (uiRest < uiMove)
            uiMove = uiRest;
        unsigned int uiSrc = size - uiMove;
        MoveItems(A::GetData(), auiIndex, uiSrc, uiMove, sizeof(T));
        size -= auiCount;
    }
};

struct LocalSubBehaviorReleaseFunctor
{
    BSContainer::ForEachResult SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(BShkbAnimationGraph& arAnimGraphC);
    HandleArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >* rHandleContainer;  // +0x00
    Actor* rActorC;                                                                    // +0x08
    bool bShouldPerformRelinkC;                                                                       // +0x10
};

BSContainer::ForEachResult LocalSubBehaviorReleaseFunctor::SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    identifier.SubgraphIdentifier_ctor_BSSubGraphDataTypes();
    unsigned int i = 0;
    while (i < rHandleContainer->size && identifier.ulIdentifier == 0)
    {
        if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->ReleaseSubGraph(arAnimGraphC, rHandleContainer->Data()[i], identifier, bShouldPerformRelinkC))
        {
            rHandleContainer->RemoveFast(i, 1);
            if (rActorC->pCurrentProcess)
                rActorC->pCurrentProcess->RemoveSubGraphIdleManagerRoot(identifier);
        }
        else
            ++i;
    }
    return BSContainer::Continue;
}
}   // namespace ns_SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils

// @f4 0x140f980d0  bscore/bsstring.h:980
namespace ns_BSStaticStringT_260_operator_add_assign_BGSAnimationSystemUtils {
struct BSStaticStringT { char pad00[0x108]; char* pString; };   // the members used here

uint64_t BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(uint64_t, uint64_t);


uint64_t BSStaticStringT_260_operator_add_assign_BGSAnimationSystemUtils(uint64_t self, BSStaticStringT* arString)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arString->pString);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(""));
    return self;
}
}   // namespace ns_BSStaticStringT_260_operator_add_assign_BGSAnimationSystemUtils

// @f4 0x140f98120
namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BSResponse {
extern "C" void BSTScatterTableBase_KillTable_BSResponse(void* self, void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* self, void* param);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* PreloadResponsesInitializationPolicy_vftable;
extern "C" void* ResponseDefinitionMissPolicy_vftable;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BSResponse;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t BSTScatterTableKernel_NoOpFunctor_BSResponse;

struct BSTObjectDictionary_scalar_deleting_dtor_BSResponse_Struct
{
    void* vtable0;
    void* vtable8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" BSTObjectDictionary_scalar_deleting_dtor_BSResponse_Struct* BSTObjectDictionary_scalar_deleting_dtor_BSResponse(BSTObjectDictionary_scalar_deleting_dtor_BSResponse_Struct* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BSResponse(reinterpret_cast<uint8_t*>(self) + 0x20, &BSTScatterTableKernel_NoOpFunctor_BSResponse, 1);
    self->vtable8 = &PreloadResponsesInitializationPolicy_vftable;
    self->vtable0 = &ResponseDefinitionMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_BSResponse = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BSResponse

// @f4 0x140f981b0
namespace ns_BSTObjectDictionary_scalar_deleting_dtor_IHandlerFunctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char HandlerCreationMissPolicy_vftable[];
extern unsigned char NoInitializationPolicy_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;
void* BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectDictionary_scalar_deleting_dtor_IHandlerFunctor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&apArg1->m20, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, 1);
    apArg1->m8 = NoInitializationPolicy_vftable;
    apArg1->m0 = HandlerCreationMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_IHandlerFunctor = 0;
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
}   // namespace ns_BSTObjectDictionary_scalar_deleting_dtor_IHandlerFunctor

// @f4 0x140f98240
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResponse {
// A reference-counted object whose first vtable slot releases it.  Original: BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPol.... src: reasoned name
struct BSResponse {
    virtual ~BSResponse();
    long uiRefCount;      // 0x08
};

// The head of the owning object.  src: reasoned name
struct BSTScatterTableEntry {
    void* Key;         // 0x00
    BSResponse* Value;      // 0x08
    void* pNext;         // 0x10
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heapLock, int32_t* heapState);
extern "C" void MemoryManager_Deallocate(void* heapLock, void* block, int32_t mode);
extern "C" void BSFixedString_dtor(void* object);

// Scalar deleting destructor: drop the reference, destroy the base and free the
// object through the engine heap when the deleting flag is set.  src: reasoned name
BSTScatterTableEntry* RefHolder_dtor(BSTScatterTableEntry* holder, int32_t flags)
{
    holder->pNext = 0;
    BSResponse* ref = holder->Value;
    if (ref != 0) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0)
            delete ref;
    }
    BSFixedString_dtor(holder);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, holder, 0);
    }
    return holder;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResponse

// @f4 0x140f982c0
namespace ns_HandlerCreationMissPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class HandlerCreationMissPolicy;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AV?$HandlerCreationMissPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~HandlerCreationMissPolicy() {}
};

// src: RTTI (slot 0 of HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~HandlerCreationMissPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HandlerCreationMissPolicy_scalar_deleting_dtor

// @f4 0x140f98310
namespace ns_NoInitializationPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class IHandlerFunctor;

template <class T0, class T1> class NoInitializationPolicy;

// src: RTTI (.?AV?$NoInitializationPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~NoInitializationPolicy() {}
};

// src: RTTI (slot 0 of NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~NoInitializationPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoInitializationPolicy_scalar_deleting_dtor

// @f4 0x140f98360
namespace ns_PreloadResponsesInitializationPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class PreloadResponsesInitializationPolicy;

// src: RTTI (.?AV?$PreloadResponsesInitializationPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~PreloadResponsesInitializationPolicy() {}
};

// src: RTTI (slot 0 of PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~PreloadResponsesInitializationPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PreloadResponsesInitializationPolicy_scalar_deleting_dtor

// @f4 0x140f983b0
namespace ns_ResponseDefinitionMissPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class ResponseDefinitionMissPolicy;

// src: RTTI (.?AV?$ResponseDefinitionMissPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~ResponseDefinitionMissPolicy() {}
};

// src: RTTI (slot 0 of ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~ResponseDefinitionMissPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ResponseDefinitionMissPolicy_scalar_deleting_dtor

// @f4 0x140f98400
namespace ns_AnimationGraph_scalar_deleting_dtor {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void AnimationGraph_dtor(void* object);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// Original: AnimationGraph::scalar deleting destructor. src: reasoned name; destructor clears a singleton and optionally frees its allocation.
void* DeleteSingletonOwner(void* object, unsigned int flags)
{
    AnimationGraph_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AnimationGraph_scalar_deleting_dtor

// @f4 0x140f98460
namespace ns_BSRagdollDriverInterface_scalar_deleting_dtor {
struct MemoryManager;

struct BSRagdollDriverInterface
{
    const void* vtable;
};

extern const void* BSRagdollDriverInterface_vftable[];
extern BSRagdollDriverInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSIRagdollDriverSingleton_dtor(BSRagdollDriverInterface* driver);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSRagdollDriverInterface* BSRagdollDriverInterface_scalar_deleting_dtor(BSRagdollDriverInterface* driver, uint32_t deleteFlags)
{
    driver->vtable = BSRagdollDriverInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = 0;
    BSIRagdollDriverSingleton_dtor(driver);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, driver, false);
    }
    return driver;
}
}   // namespace ns_BSRagdollDriverInterface_scalar_deleting_dtor

// @f4 0x140f984d0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
extern "C" void* BSTObjectArena_Reserve_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct BSTObjectArena {
    uint8_t unk00[0x30];
    uint32_t Size;
};

struct Node {
    uint8_t unk00[8];
    uint8_t flag08;
    uint8_t unk09[7];
    void* ptr10;
};

extern "C" uint32_t BSTObjectArena_Add_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(BSTObjectArena* self, Node* arElem)
{
    Node* node = static_cast<Node*>(BSTObjectArena_Reserve_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(self));
    if (node != nullptr) {
        BSFixedString_ctor_2(node, arElem);
        node->flag08 = arElem->flag08;
        node->ptr10 = arElem->ptr10;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x140f98530  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_BSFixedString_bool_SubgraphIdentifier {
uint64_t BSTObjectArena_Reserve_BSTTuple_BSFixedString_bool_SubgraphIdentifier();
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_BSTTuple_BSFixedString_bool_SubgraphIdentifier(layout::BSTObjectArena_BSTTuple_BSTTuple_BSFixedString* self, uint64_t amValue)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BSTTuple_BSFixedString_bool_SubgraphIdentifier();
    if (!(callResult1 == 0)) {
        BSFixedString_ctor_3(callResult1, amValue);
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(amValue + 0x8);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(amValue + 0x10);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value5;
        const uint32_t value7 = self->Size;
        return (value7 - 1);
    }
    const uint32_t value2 = self->Size;
    return (value2 - 1);
}
}   // namespace ns_BSTObjectArena_Add_BSFixedString_bool_SubgraphIdentifier

// @f4 0x140f98590  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140f985c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_bool_SubgraphIdentifier {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_bool_SubgraphIdentifier

// @f4 0x140f98630  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_SubgraphIdentifier {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* pData; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr str; uint8_t pad[16]; };
struct Page { Item cBuffer[32]; Page* pNext; };
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; Item* pCurrAddPos; Item* pCurrHeadPos; uint32_t Size;
    void PopFront(bool freePages) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, pHead); }
        else { pHead->pNext = pAvail; pAvail = pHead; }
        pHead = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: PDB 1.10.155 (name)
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) { pCurrHeadPos->~Item(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[32]) PopFront(abFreeMemory); --Size; }
    while (pHead != NULL) { PopFront(abFreeMemory); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) { Page* pnext = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = pnext; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_SubgraphIdentifier

// @f4 0x140f98780  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* pData; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[16]; };
struct Page { Item cBuffer[32]; Page* pNext; };
struct BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; Item* pCurrAddPos; Item* pCurrHeadPos; uint32_t Size;
    void PopFront(bool freePages) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, pHead); }
        else { pHead->pNext = pAvail; pAvail = pHead; }
        pHead = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32::Clear(bool abFreeMemory) {
    while (Size != 0) { pCurrHeadPos->~Item(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[32]) PopFront(abFreeMemory); --Size; }
    while (pHead != NULL) { PopFront(abFreeMemory); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) { Page* pnext = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = pnext; }
    }
}
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140f988e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear {
struct BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page {
    void* cBuffer[32];
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pNext;
};

struct BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pHead;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page** ppTail;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pCurr;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32* list, BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* block);

inline void DiscardBlock(BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32* list, BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* block, BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* next, bool release)
{
    if (block == list->pCurr) {
        list->pCurrAddPos = 0;
        list->pCurrHeadPos = 0;
        list->ppTail = &list->pHead;
        list->pCurr = 0;
    } else {
        list->pCurrHeadPos = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->pNext = list->pAvail;
        list->pAvail = list->pHead;
    }
    list->pHead = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear(BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32* list, bool abFreeMemory)
{
    if (list->Size != 0) {
        do {
            BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* block = list->pHead;
            list->pCurrHeadPos += 1;
            if (list->pCurrHeadPos >= block->cBuffer + 32)
                DiscardBlock(list, block, block->pNext, abFreeMemory);
            --list->Size;
        } while (list->Size != 0);
    }
    if (list->pHead != 0) {
        do {
            DiscardBlock(list, list->pHead, list->pHead->pNext, abFreeMemory);
        } while (list->pHead != 0);
    }
    list->pCurr = 0;
    list->pCurrAddPos = 0;
    list->pCurrHeadPos = 0;
    list->ppTail = &list->pHead;
    if (abFreeMemory) {
        while (list->pAvail != 0) {
            BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pnext = list->pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->pAvail);
            list->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140f98a30  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_SubgraphIdentifier_32 {
struct BSTObjectArena {
    uint64_t pScrapHeap;
    uint8_t* pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint8_t* pCurrHeadPos;
    int32_t Size;
};

void BSFixedString_dtor(uint8_t* cursor);
void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_32(BSTObjectArena* object, bool flag);

void BSTObjectArena_ClearFront_SubgraphIdentifier(BSTObjectArena* object, bool abFreeMemory)
{
    BSFixedString_dtor(object->pCurrHeadPos);
    object->pCurrHeadPos += 0x18;
    if (object->pCurrHeadPos >= object->pHead + 0x300) {
        BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_32(object, abFreeMemory);
    }
    --object->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_SubgraphIdentifier_32

// @f4 0x140f98a80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSBehaviorRootData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BGSBehaviorRootData(void* self, uint8_t flag);

struct BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32
{
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    uint32_t Size;
};

extern "C" void BSTObjectArena_ClearFront_BGSBehaviorRootData(BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32* self, uint8_t abFreeMemory)
{
    uint64_t* entry = reinterpret_cast<uint64_t*>(self->pCurrHeadPos);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(entry) + 8);
    BSFixedString_dtor(entry);
    self->pCurrHeadPos += 0x20;
    if (self->pCurrHeadPos >= self->pHead + 0x400) {
        BSTObjectArena_RemoveHeadPage_BGSBehaviorRootData(self, abFreeMemory);
    }
    --self->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSBehaviorRootData

// @f4 0x140f98ae0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page
{
    void* cBuffer[32];
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pNext;
};

struct BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32
{
    void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pHead;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page** ppTail;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pCurr;
    BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32* pool, BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* block);

void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32::BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->cBuffer + 32)
    {
        BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Page* next = pHead->pNext;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140f98b70  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSFixedString_8 {
void BSFixedString_ctor(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_BSFixedString_8(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSFixedString_8

// @f4 0x140f98cc0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;

extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create()
{
    void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
    BSIRagdollDriverSingleton_ctor(obj);
    BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = obj;
    BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    return obj;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create

// @f4 0x140f98d80  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSResponse {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_BSResponse(void** apEntry)
{
	apEntry[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSResponse

// @f4 0x140f98e60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_short_BSTScatterTableHeapAllocator {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct BSTScatterTableEntry_short_short
{
    uint16_t Key;
    uint16_t Value;
    uint32_t unk04;
    BSTScatterTableEntry_short_short* pNext;
};

// The lookup side of the table.  src: reasoned from the target listing
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_short_short* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_short_short* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_short_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, uint16_t* aKey, uint16_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry_short_short* result = 0;
    BSTScatterTableEntry_short_short* entry = 0;
    if (table->pTable != 0)
        entry = &table->pTable[hash & (table->uiSize - 1)];

    if (entry != 0 && entry->pNext != 0) {
        do {
            if (entry->Key == *aKey) {
                result = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry != 0 && entry != table->pTerminator);
    }

    bool found = result != 0;
    if (found)
        *aValue = result->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_short_BSTScatterTableHeapAllocator

// @f4 0x140f98ef0  game/ai/animation/BGSAnimationSystemUtils.cpp:111
namespace ns_BSRagdollDriverInterface_GetRagdollBoneIndexImpl {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, static_cast<unsigned short>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cfdbd0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
public:
    BSTHashMap<short, short, BSTDefaultScatterTable> RagdollSkeletonRemapper;
};

extern const hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

class hknpRagdollData : public hkReferencedObject {
public:
    uint64_t m_materials_m_data;
    uint64_t unk018;
    uint64_t m_motionProperties_m_data;
    uint64_t unk028;
    uint64_t m_motionCinfos_m_data;
    uint64_t unk038;
    uint64_t m_bodyCinfos_m_data;
    uint64_t unk048;
    uint64_t m_constraintCinfos_m_data;
    uint64_t unk058;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_referencedObjects;
};

class hkbRagdollInterface;

class hknpRagdoll;
class hkbnpRagdollInterface {
public:
    hknpRagdollData* getRagdollData() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_physicsInterface_m_pntr;
    hknpRagdoll* m_ragdoll_m_pntr;
};

namespace BSRagdollUtils {
hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_ragdollDriver_m_pntr;
    hkbRagdollInterface* m_ragdollInterface;
};

class hkbContext {
public:
    hkbCharacter* m_character;
};

namespace {
class BSRagdollDriverInterface {
public:
    virtual short GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx);
};
}

// src: PC_PDB_2019 0x140f98ef0
short BSRagdollDriverInterface::GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx)
{
    short iindex = aBehaviorRagdollBoneIdx;
    hkbRagdollInterface* pinterface = arContext.m_character->m_ragdollInterface;
    hkbnpRagdollInterface* pragdollInterface = BSRagdollUtils::GetNPRagdollInterface(pinterface);
    if (pragdollInterface && pragdollInterface->m_ragdoll_m_pntr) {
        hkbnpRagdollSkeletonRemapData* premap = 0;
        const hkArray<hkReferencedObject*, hkContainerHeapAllocator>& objects = pragdollInterface->getRagdollData()->m_referencedObjects;
        for (int i = 0; i < objects.getSize() && !premap; ++i) {
            hkReferencedObject* pobject = objects[i];
            if (pobject && pobject->getClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                premap = static_cast<hkbnpRagdollSkeletonRemapData*>(objects[i]);
        }
        if (premap)
            premap->RagdollSkeletonRemapper.GetAt(aBehaviorRagdollBoneIdx, iindex);
    }
    return iindex;
}
}   // namespace ns_BSRagdollDriverInterface_GetRagdollBoneIndexImpl

// @f4 0x140f99010  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_short_Hash {
uint64_t BSCRC32_GenerateCRC_2(uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_short_Hash(uint64_t self, uint64_t aKey)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(aKey);
    BSCRC32_GenerateCRC_2(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_short_Hash

// @f4 0x140f99060  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSResponse;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse;
Singleton* BSTObjectDictionary_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSTObjectDictionary()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSResponse)
        BSTSingletonSDMBase_pinstanceS_BSResponse = BSTObjectDictionary_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse);
}

// @f4 0x140f990a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimationFileManagerSingleton {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AnimationFileManagerSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton)
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationFileManagerSingleton

// @f4 0x140f990d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationGraph;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationGraph)
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = AnimationGraph_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140f99100  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSAlignBoneModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSAlignBoneModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSAlignBoneModifierInterface

// @f4 0x140f99130  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSDirectAtModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSDirectAtModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSDirectAtModifierInterface

// @f4 0x140f99160  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSLookAtModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSLookAtModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSLookAtModifierInterface

// @f4 0x140f99190  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSPassByTargetTriggerModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSPassByTargetTriggerModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSPassByTargetTriggerModifierInterface

// @f4 0x140f991c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSRagdollContactListenerModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSRagdollContactListenerModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSRagdollContactListenerModifierInterface

// @f4 0x140f991f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSRagdollDriverInterface {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;

extern "C" void BSTSingletonSDM_InitSDM_BSRagdollDriverInterface()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface == nullptr) {
        void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = obj;
        BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSRagdollDriverInterface

// @f4 0x140f99240  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSResponse {
struct FormRegistry;
struct Form;

extern FormRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse;
extern Form* BSTSingletonSDMBase_pinstanceS_BSResponse;
extern Form* BSTObjectDictionary_ctor(FormRegistry* registry);

void BSTSingletonSDMBase_InitSDM_BSResponse() {
    if (!BSTSingletonSDMBase_pinstanceS_BSResponse) {
        BSTSingletonSDMBase_pinstanceS_BSResponse = BSTObjectDictionary_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSResponse

// @f4 0x140f99270  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_IHandlerFunctor {
union State
{
    volatile __int64 value;
    uint32_t halves[2];
};

extern void* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;
extern unsigned char BSTObjectDictionary_vftable[];
extern unsigned char BSTObjectDictionary_vftable_2[];
extern unsigned char BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor[];
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_IHandlerFunctor;
extern void* cBuffer_8_BGSAnimationSystemUtils;
extern void* cBuffer_36_BGSAnimationSystemUtils;
extern uint32_t cBuffer_44_BGSAnimationSystemUtils;
extern volatile uint32_t cBuffer_76_BGSAnimationSystemUtils;
extern void* cBuffer_48_BGSAnimationSystemUtils;
extern void* cBuffer_64;
extern State cBuffer_72_BGSAnimationSystemUtils;

void BSTSingletonSDMBase_InitSDM_IHandlerFunctor(void)
{
    if (BSTSingletonSDMBase_pinstanceS_IHandlerFunctor == nullptr) {
        __int64 zero = 0;
        void* v1 = BSTObjectDictionary_vftable;
        void* v2 = &BSTSingletonSDMOpStaticBuffer_cBuffer_IHandlerFunctor;
        void* v4 = BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor;
        BSTSingletonSDMOpStaticBuffer_cBuffer_IHandlerFunctor = v1;
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor = v2;
        cBuffer_8_BGSAnimationSystemUtils = BSTObjectDictionary_vftable_2;
        cBuffer_72_BGSAnimationSystemUtils.halves[0] = (uint32_t)zero;
        cBuffer_48_BGSAnimationSystemUtils = v4;
        cBuffer_36_BGSAnimationSystemUtils = (void*)zero;
        cBuffer_44_BGSAnimationSystemUtils = (uint32_t)zero;
        cBuffer_64 = (void*)zero;
        cBuffer_76_BGSAnimationSystemUtils = (uint32_t)zero;
        cBuffer_72_BGSAnimationSystemUtils.value;
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor = v2;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_IHandlerFunctor

// @f4 0x140f992f0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileManagerSingleton {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationFileManagerSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton)
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationFileManagerSingleton

// @f4 0x140f99320  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationGraph {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationGraph;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationGraph()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationGraph)
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = AnimationGraph_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationGraph

// @f4 0x140f99350  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSAlignBoneModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSAlignBoneModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSAlignBoneModifierInterface

// @f4 0x140f99380  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSDirectAtModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSDirectAtModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSDirectAtModifierInterface

// @f4 0x140f993b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSLookAtModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSLookAtModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSLookAtModifierInterface

// @f4 0x140f993e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSPassByTargetTriggerModifierInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSPassByTargetTriggerModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSPassByTargetTriggerModifierInterface

// @f4 0x140f99410  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSRagdollContactListenerModifierInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface)
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface);
}

// @f4 0x140f99440  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSRagdollDriverInterface {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;

extern "C" void BSTSingletonSDMBase_InitSDM_BSRagdollDriverInterface()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface == nullptr) {
        void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = obj;
        BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSRagdollDriverInterface

// @f4 0x140f99490  bsanimation/AnimationFileManagerSingleton.h:106

extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton;
extern void* IAnimationClipLoaderSingleton_pInstance;

void* AnimationFileManagerSingleton_ctor(void* aManager);

void AnimationFileManagerSingleton::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton);
    }
    IAnimationClipLoaderSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
}


// @f4 0x140f994c0  game/ai/animation/BSAlignBoneModifierInterface.h:62

extern void* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface;
extern void* BSIAlignBoneModifierSingleton_pInstanceS;

void* BSAlignBoneModifierInterface_ctor(void* aManager);

void BSAlignBoneModifierInterface::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface);
    }
    BSIAlignBoneModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
}


// @f4 0x140f994f0  game/ai/animation/BSDirectAtModifierInterface.h:59

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface[];
extern void* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern void* BSIDirectAtModifierSingleton_pInstanceS;

void* BSDirectAtModifierInterface_ctor(const void* source);

void BSDirectAtModifierInterface::InitSDM()
{
    void* instance = BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
    if (instance == 0)
    {
        instance = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface);
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = instance;
    }
    BSIDirectAtModifierSingleton_pInstanceS = instance;
}


// @f4 0x140f99520  game/ai/animation/BSLookAtModifierInterface.h:72

extern void* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
extern void* BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
extern void* BSILookAtModifierSingleton_pInstanceS;

void* BSLookAtModifierInterface_ctor(void* aManager);

void BSLookAtModifierInterface::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
    }
    BSILookAtModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
}


// @f4 0x140f99550  game/ai/animation/BSPassByTargetTriggerModifierInterface.h:60

extern void* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface;
extern void* BSIPassByTargetTriggerModifierSingleton_pInstanceS;

void* BSPassByTargetTriggerModifierInterface_ctor(void* aManager);

void BSPassByTargetTriggerModifierInterface::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface);
    }
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
}


// @f4 0x140f99580  game/ai/animation/BSRagdollContactListenerModifierInterface.h:67
namespace ns_BSRagdollContactListenerModifierInterface_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface;
extern void* BSIRagdollContactListenerModifierSingleton_pInstanceS;

void* BSRagdollContactListenerModifierInterface_ctor(void* aManager);

void BSRagdollContactListenerModifierInterface_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface);
    }
    BSIRagdollContactListenerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_InitSDM

// @f4 0x140f995b0  game/ai/animation/BGSAnimationSystemUtils.cpp:136
namespace ns_BSRagdollDriverInterface_InitSDM {
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern "C" void* BSIRagdollDriverSingleton_pInstanceS;
extern "C" char BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);

extern "C" void BSRagdollDriverInterface_InitSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
    if (p == nullptr) {
        char* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        *reinterpret_cast<void**>(obj) = &BSRagdollDriverInterface_vftable;
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = obj;
        BSIRagdollDriverSingleton_pInstanceS = obj;
        return;
    }
    BSIRagdollDriverSingleton_pInstanceS = p;
}
}   // namespace ns_BSRagdollDriverInterface_InitSDM

// @f4 0x140f99620  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSResponse {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* BSTSingletonSDMBase_pinstanceS_BSResponse_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSResponse_global) {
        BSTSingletonSDMBase_pinstanceS_BSResponse_global->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_BSResponse_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSResponse

// @f4 0x140f99650  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_IHandlerFunctor {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global) {
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_IHandlerFunctor

// @f4 0x140f99680  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationGraph;
void AnimationGraph_dtor(void*);

void BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationGraph != 0)
    {
        AnimationGraph_dtor(BSTSingletonSDMBase_pinstanceS_AnimationGraph);
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140f996b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSAlignBoneModifierInterface {

extern BSAlignBoneModifierInterface* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSAlignBoneModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global->~BSAlignBoneModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSAlignBoneModifierInterface

// @f4 0x140f996e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSDirectAtModifierInterface {

extern BSDirectAtModifierInterface* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSDirectAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global->~BSDirectAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSDirectAtModifierInterface

// @f4 0x140f99710  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSLookAtModifierInterface {

extern BSLookAtModifierInterface* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSLookAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global->~BSLookAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSLookAtModifierInterface

// @f4 0x140f99740  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSPassByTargetTriggerModifierInterface {

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSPassByTargetTriggerModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global->~BSPassByTargetTriggerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSPassByTargetTriggerModifierInterface

// @f4 0x140f99770  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSRagdollDriverInterface {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class BSRagdollDriverInterface {
public:
    virtual ~BSRagdollDriverInterface();
};

extern BSRagdollDriverInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global->~BSRagdollDriverInterface();
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSRagdollDriverInterface

// @f4 0x140f997a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSResponse {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* BSTSingletonSDMBase_pinstanceS_BSResponse_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSResponse_global) {
        BSTSingletonSDMBase_pinstanceS_BSResponse_global->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_BSResponse_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSResponse

// @f4 0x140f997d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_IHandlerFunctor {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global) {
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_IHandlerFunctor

// @f4 0x140f99800  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationGraph {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationGraph;
void AnimationGraph_dtor(void*);

void BSTSingletonSDMBase_KillSDM_AnimationGraph()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationGraph != 0)
    {
        AnimationGraph_dtor(BSTSingletonSDMBase_pinstanceS_AnimationGraph);
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationGraph

// @f4 0x140f99830  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSAlignBoneModifierInterface {

extern BSAlignBoneModifierInterface* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>
struct BSAlignBoneModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global->~BSAlignBoneModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSAlignBoneModifierInterface

// @f4 0x140f99860  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSDirectAtModifierInterface {

extern BSDirectAtModifierInterface* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>
struct BSDirectAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global->~BSDirectAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSDirectAtModifierInterface

// @f4 0x140f99890  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSLookAtModifierInterface {

extern BSLookAtModifierInterface* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>
struct BSLookAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global->~BSLookAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSLookAtModifierInterface

// @f4 0x140f998c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSPassByTargetTriggerModifierInterface {

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>
struct BSPassByTargetTriggerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global->~BSPassByTargetTriggerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSPassByTargetTriggerModifierInterface

// @f4 0x140f998f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollDriverInterface {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class BSRagdollDriverInterface {
public:
    virtual ~BSRagdollDriverInterface();
};

extern BSRagdollDriverInterface* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSRagdollDriverInterface>>>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global->~BSRagdollDriverInterface();
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollDriverInterface

// @f4 0x140f99920  game/ai/animation/BSAlignBoneModifierInterface.h:71
namespace ns_BSAlignBoneModifierInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
class BSIAlignBoneModifierSingleton;
extern "C" BSIAlignBoneModifierSingleton* BSIAlignBoneModifierSingleton_pInstanceS;

extern "C" void BSAlignBoneModifierInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
    BSIAlignBoneModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = nullptr;
    }
}
}   // namespace ns_BSAlignBoneModifierInterface_KillSDM

// @f4 0x140f99960  game/ai/animation/BSDirectAtModifierInterface.h:66
namespace ns_BSDirectAtModifierInterface_KillSDM {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface; // static buffer instance pointer
extern unsigned __int64 BSIDirectAtModifierSingleton_pInstanceS; // singleton instance pointer


void BSDirectAtModifierInterface_KillSDM()
{
    BSIDirectAtModifierSingleton* instance = (BSIDirectAtModifierSingleton*)BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
    BSIDirectAtModifierSingleton_pInstanceS = 0;
    if (instance != nullptr)
    {
        instance->~BSIDirectAtModifierSingleton();
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = 0;
    }
}
}   // namespace ns_BSDirectAtModifierInterface_KillSDM

// @f4 0x140f999a0  game/ai/animation/BSLookAtModifierInterface.h:79
namespace ns_BSLookAtModifierInterface_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct BSLookAtModifierInterface {
    virtual ~BSLookAtModifierInterface();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;  // the cached result
class BSILookAtModifierSingleton;
extern BSILookAtModifierSingleton* BSILookAtModifierSingleton_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSLookAtModifierInterface_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
    BSILookAtModifierSingleton_pInstanceS = 0;
    if (result) {
        reinterpret_cast<BSLookAtModifierInterface*>(result)->~BSLookAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = 0;
    }
}
}   // namespace ns_BSLookAtModifierInterface_KillSDM

// @f4 0x140f999e0  game/ai/animation/BSPassByTargetTriggerModifierInterface.h:67
namespace ns_BSPassByTargetTriggerModifierInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
class BSIPassByTargetTriggerModifierSingleton;
extern "C" BSIPassByTargetTriggerModifierSingleton* BSIPassByTargetTriggerModifierSingleton_pInstanceS;

extern "C" void BSPassByTargetTriggerModifierInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = nullptr;
    }
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_KillSDM

// @f4 0x140f99a20  game/ai/animation/BGSAnimationSystemUtils.cpp:145
namespace ns_BSRagdollDriverInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern "C" uint64_t BSIRagdollDriverSingleton_pInstanceS;

extern "C" void BSRagdollDriverInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
    BSIRagdollDriverSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = nullptr;
    }
}
}   // namespace ns_BSRagdollDriverInterface_KillSDM

// @f4 0x140f99a60  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResponse {
// Same code as 0x140043a30 (matched). Original: BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedStrin...

void BSTScatterTableKernel_NoOpFunctor_BSResponse()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResponse

// @f4 0x140f99d40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_32 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x08];
    Node* pHead;
    Node** ppTail;
    Node* pCurr;
    Node* pAvail;
    void* pCurrAddPos;
    Node* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_32(BSTObjectArena* object, bool abFreeMemory)
{
    Node* node = object->pHead;
    Node* next = node->unknown300;
    if (node == object->pCurr)
    {
        object->ppTail = &object->pHead;
        object->pCurrAddPos = NULL;
        object->pCurrHeadPos = NULL;
        object->pCurr = NULL;
    }
    else
    {
        object->pCurrHeadPos = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->pHead = next;
    }
    else
    {
        node->unknown300 = object->pAvail;
        Node* previousHead = object->pHead;
        object->pHead = next;
        object->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_SubgraphIdentifier_32

// @f4 0x140f99dc0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSBehaviorRootData {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32
{
    QueueBlockPool* pScrapHeap;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueueBlock* pCurrAddPos;
    QueueBlock* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_BGSBehaviorRootData(BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->pHead;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->pCurr)
    {
        queue->ppTail = &head;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    }
    else
    {
        queue->pCurrHeadPos = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->pAvail;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->pAvail = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSBehaviorRootData

// @f4 0x140f99e40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->pCurrAddPos = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140f99ed0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
struct Page;
struct BSTObjectArena   // the members used here
{
    char pad00[0x8];
    Page** ppTail;   // 0x08
    Page* pCurr;   // 0x10
    Page* pAvail;   // 0x18
    char* pCurrAddPos;   // 0x20
    char* pCurrHeadPos;   // 0x28
    unsigned int Size;   // 0x30
};

extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(BSTObjectArena* pool)
{
    Page* cur_blk = pool->pCurr;
    if (!cur_blk || reinterpret_cast<uint8_t*>(pool->pCurrAddPos) == reinterpret_cast<uint8_t*>(cur_blk) + 768) {
        uint8_t* blk = reinterpret_cast<uint8_t*>(pool->pAvail);
        if (blk) {
            pool->pAvail = reinterpret_cast<Page*>(*reinterpret_cast<uint8_t**>(blk + 768));
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 776);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 768) = nullptr;
            *reinterpret_cast<uint8_t**>(pool->ppTail) = blk;
            pool->ppTail = reinterpret_cast<Page**>(blk + 768);
        }
        pool->pCurr = reinterpret_cast<Page*>(blk);
        pool->pCurrAddPos = reinterpret_cast<char*>(blk);
        if (!pool->pCurrHeadPos) {
            pool->pCurrHeadPos = reinterpret_cast<char*>(blk);
        }
    }
    void* presult = pool->pCurrAddPos;
    ++(pool->Size);
    pool->pCurrAddPos = reinterpret_cast<char*>(static_cast<uint8_t*>(presult) + 24);
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x140f99f60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTTuple_BSFixedString_bool_SubgraphIdentifier {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x300];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_BSTTuple_BSFixedString_bool_SubgraphIdentifier(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x300) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x18;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTTuple_BSFixedString_bool_SubgraphIdentifier

// @f4 0x140f99ff0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140f9a0f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8 {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    BSFixedString* data; // 08
    uint32_t iSize;       // 10
    uint32_t IsInline() const { return capacity >> 31; }
    BSFixedString* Data() { return IsInline() ? (BSFixedString*)&data : data; }
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* array, uint32_t newSize, uint32_t itemSize, uint32_t alignment);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_BSFixedString_8(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* array, uint32_t first, uint32_t count);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* array, uint32_t first, uint32_t count);

bool BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->Data()) {
            uint32_t count = array->iSize;
            BSFixedString* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    p->~BSFixedString();
                    ++p;
                    --n;
                } while (n);
            }
            array->iSize = 0;
        }
    } else {
        uint32_t size = array->iSize;
        if (aiNewSize == size) {
            bres = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (aiNewSize > capacity) {
                if (capacity == 0)
                    bres = BSTSmallArrayHeapAllocatorCore_Allocate(array, aiNewSize, 8, 8);
                else
                    bres = BSTSmallArrayHeapAllocatorCore_Reallocate(array, aiNewSize, size, 0, 0, 8, 8);
                if (bres)
                    BSTArray_ConstructDefaultItems_BSFixedString_8(array, array->iSize, aiNewSize - array->iSize);
            } else if (aiNewSize < size) {
                BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems(array, aiNewSize, size - aiNewSize);
            } else {
                BSTArray_ConstructDefaultItems_BSFixedString_8(array, array->iSize, aiNewSize - array->iSize);
            }
        }
    }
    if (bres)
        array->iSize = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x140f9a200  game/ai/animation/BGSAnimationSystemUtils.cpp:101
void BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(void* first, void* second, uint32_t third);

// Forwards to BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace without the object pointer.
void BSRagdollDriverInterface_TransformCharacterWorldSpacePoseToWorldSpaceImpl(void* self, void* arContext, void* apPose, uint32_t aNumBones)
{
    BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(arContext, apPose, aNumBones);
}

// @f4 0x140f9a220  game/ai/animation/BGSAnimationSystemUtils.cpp:91
void BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(unsigned __int64, unsigned __int64, unsigned int);

void BSRagdollDriverInterface_TransformWorldSpacePoseToCharacterWorldSpaceImpl(void*, unsigned __int64 arContext, unsigned __int64 apPose, unsigned int aNumBones)
{
	BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(arContext, apPose, (unsigned int)aNumBones);
}

// @f4 0x140f9a240  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_begin {
struct BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint32_t iSize;
};

uint64_t* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_begin(BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8* object, uint64_t* result)
{
    if (object->iSize == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_begin

// @f4 0x140f9a270  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_bool {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_bool

// @f4 0x142ab3900  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils

// @f4 0x142ab3930  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAnimationSystemUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab3940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils

// @f4 0x142ab3950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils

// @f4 0x142ab3960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils

// @f4 0x142ab3970  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils

// @f4 0x142ab3980  game/ai/animation/BGSAnimationSystemUtils.cpp:151
namespace ns_init_AnimationVariableIDNames {

extern FixedString AnimationVariableIDNames_BGSAnimationSystemUtils[36];
extern FixedString* BSFixedString_ctor_char(FixedString* result, const char* name);
extern void atexit_AnimationVariableIDNames();
extern int atexit_atonexit(void (*callback)());

void init_AnimationVariableIDNames()
{
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[0], "bAllowRotation");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[1], "bAnimationDriven");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[2], "bFreezeDirectionUpdate");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[3], "bFreezeRotationUpdate");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[4], "bFreezeSpeedUpdate");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[5], "bGraphDriven");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[6], "bGraphDrivenRotation");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[7], "bIsSynced");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[8], "bPathingInterruptibleIdle");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[9], "bSpeedSynced");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[10], "bWantFullRagdoll");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[11], "IsSprinting");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[12], "IsBlocking");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[13], "iSyncForwardState");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[14], "iSyncSprintState");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[15], "pipboyUp");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[16], "bAdjust1stPersonFOV");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[17], "bRenderFirstPersonInWorld");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[18], "bBlockPOVSwitch");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[19], "bForceIdleStop");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[20], "bEquipOk");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[21], "IsBusy");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[22], "AimHeadingCurrent");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[23], "AimPitchCurrent");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[24], "iSyncGunDown");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[25], "iSyncReadyAlertRelaxed");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[26], "IsAttackReady");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[27], "bDisableAttackReady");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[28], "bIsInFlavor");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[29], "AimHeadingMaxCCW");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[30], "AimHeadingMaxCW");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[31], "bAimActive");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[32], "bAimEnabled");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[33], "bSupportedDeathAnim");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[34], "isMirrored");
    BSFixedString_ctor_char(&AnimationVariableIDNames_BGSAnimationSystemUtils[35], "bDisableInterp");
    atexit_atonexit(atexit_AnimationVariableIDNames);
}
}   // namespace ns_init_AnimationVariableIDNames

// @f4 0x142ab3c40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAnimationSystemUtils {
extern float DEG_1_BGSAnimationSystemUtils;
extern float DEG_15_BGSAnimationSystemUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSAnimationSystemUtils()
{
    DEG_15_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSAnimationSystemUtils

// @f4 0x142ab3c60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSAnimationSystemUtils {
extern float DEG_TO_RAD_BGSAnimationSystemUtils;
extern float DEG_1_BGSAnimationSystemUtils;

void init_DEG_1_BGSAnimationSystemUtils()
{
    DEG_1_BGSAnimationSystemUtils = DEG_TO_RAD_BGSAnimationSystemUtils;
}
}   // namespace ns_init_DEG_1_BGSAnimationSystemUtils

// @f4 0x142ab3c80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAnimationSystemUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSystemUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAnimationSystemUtils, 0);
}

// @f4 0x142ab3c90  game/ai/animation/BGSAnimationSystemUtils.cpp:150
namespace ns_init_bUseContoursToControlSpeedS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseContoursToControlSpeedS;   // INISetting "bUseContoursToControlSpeeds:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseContoursToControlSpeedS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseContoursToControlSpeeds:Animation": registers it with the INISettingCollection.
// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at bUseContoursToControlSpeedS)
void InitINISetting_bUseContoursToControlSpeeds_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseContoursToControlSpeedS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseContoursToControlSpeedS);
}
}   // namespace ns_init_bUseContoursToControlSpeedS

// @f4 0x142ab3cf0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils {
extern float fHk2BSScaleSC_BGSAnimationSystemUtils;
extern float fBS2HkScaleSC_BGSAnimationSystemUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils()
{
    fBS2HkScaleSC_BGSAnimationSystemUtils = 1.0f / fHk2BSScaleSC_BGSAnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils

// @f4 0x142ab3d10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils {
extern float DEG_15_BGSAnimationSystemUtils;
extern float fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils()
{
    fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils = DEG_15_BGSAnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils

// @f4 0x142ab3d30  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils {
extern float DEG_15_BGSAnimationSystemUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils = DEG_15_BGSAnimationSystemUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils

// @f4 0x142ab3d50  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSAnimationSystemUtils;
extern float fSmallAngleS_BGSAnimationSystemUtils;

void init_Movement_Constants_fSmallAngleS_BGSAnimationSystemUtils()
{
    fSmallAngleS_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils;
}

// @f4 0x142ab3d70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils {
extern float DEG_1_BGSAnimationSystemUtils;
extern float fSmallAngleSpeedS_BGSAnimationSystemUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils()
{
    fSmallAngleSpeedS_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils

// @f4 0x142ab3d90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAnimationSystemUtils {
extern float fBS2HkScaleSC_BGSAnimationSystemUtils;
extern float vBS2HkScaleSC_BGSAnimationSystemUtils;
extern float vBS2HkScaleSC_m128_f32_1_BGSAnimationSystemUtils;
extern float vBS2HkScaleSC_m128_f32_2_BGSAnimationSystemUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSAnimationSystemUtils()
{
    vBS2HkScaleSC_BGSAnimationSystemUtils = fBS2HkScaleSC_BGSAnimationSystemUtils;
    vBS2HkScaleSC_m128_f32_1_BGSAnimationSystemUtils = fBS2HkScaleSC_BGSAnimationSystemUtils;
    vBS2HkScaleSC_m128_f32_2_BGSAnimationSystemUtils = fBS2HkScaleSC_BGSAnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAnimationSystemUtils

// @f4 0x142ab3dc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAnimationSystemUtils {
extern float fHk2BSScaleSC_BGSAnimationSystemUtils;
extern float vHk2BSScaleSC_BGSAnimationSystemUtils;
extern float vHk2BSScaleSC_m128_f32_1_BGSAnimationSystemUtils;
extern float vHk2BSScaleSC_m128_f32_2_BGSAnimationSystemUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSAnimationSystemUtils()
{
    vHk2BSScaleSC_BGSAnimationSystemUtils = fHk2BSScaleSC_BGSAnimationSystemUtils;
    vHk2BSScaleSC_m128_f32_1_BGSAnimationSystemUtils = fHk2BSScaleSC_BGSAnimationSystemUtils;
    vHk2BSScaleSC_m128_f32_2_BGSAnimationSystemUtils = fHk2BSScaleSC_BGSAnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAnimationSystemUtils

// @f4 0x142be7e30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils {
// Exit-time teardown of the global handle table (0x200000 entries): releases each entry's reference, last entry
// first, deleting objects whose handle reference count drops to zero.

class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08 (low 10 bits: references)
};

struct HandleEntry
{
	void Release()
	{
		BSHandleRefObject* held = object;
		if (held && (_InterlockedDecrement(&held->refCount) & 0x3FF) == 0)
			held->DeleteThis();
	}

	BSHandleRefObject* object;  // 00
	uint64_t uiTimestamp;             // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils()
{
	int32_t i = 0x1FFFFF;
	HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
	for (; i >= 0; --i) {
		--entry;
		entry->Release();
	}
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils

// @f4 0x142be7e90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAnimationSystemUtils

// @f4 0x142be7ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAnimationSystemUtils

// @f4 0x142be7eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSAnimationSystemUtils

// @f4 0x142be7ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAnimationSystemUtils

// @f4 0x142be7ed0
namespace ns_atexit_AnimationVariableIDNames {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

extern BSFixedString AnimationVariableIDNames_BGSAnimationSystemUtils[36];

void atexit_AnimationVariableIDNames()
{
    BSFixedString* p = AnimationVariableIDNames_BGSAnimationSystemUtils + 36;
    for (int i = 35; i >= 0; --i)
    {
        --p;
        p->~BSFixedString();
    }
}
}   // namespace ns_atexit_AnimationVariableIDNames

// @f4 0x142be7f10
namespace ns_atexit_bUseContoursToControlSpeedS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseContoursToControlSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at bUseContoursToControlSpeedS)
void DestroyINISetting_bUseContoursToControlSpeeds_Animation()
{
	bUseContoursToControlSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseContoursToControlSpeedS));
	Setting_dtor(&bUseContoursToControlSpeedS);
}
}   // namespace ns_atexit_bUseContoursToControlSpeedS

// @f4 0x142be7f50
namespace ns_atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSAnimationSystemUtils::InitializeActorInstant::randomClipStartTimePercentageSC'

extern char randomClipStartTimePercentageSC;
void BSFixedString_dtor(void *object);

void atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC() { BSFixedString_dtor(&randomClipStartTimePercentageSC); }
}   // namespace ns_atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC
