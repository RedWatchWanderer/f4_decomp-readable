// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <utility>
#include <cstdint>

// @f4 0x140f90250
namespace ns_lambda_3917b636_operator_call_BGSAnimationSystemUtils {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_BGSAnimationSystemUtils(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSAnimationSystemUtils

// @f4 0x140f902a0
namespace ns_lambda_4b841932_operator_call_BGSAnimationSystemUtils {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSAnimationSystemUtils(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSAnimationSystemUtils

// @f4 0x140f90300
namespace ns_lambda_60fd6728_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_60fd6728_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_60fd6728_operator_call

// @f4 0x140f90330
namespace ns_lambda_ed62f482_operator_call {
struct BGSObjectInstance
{
	void* pObject;
};

struct EquippedItem
{
	BGSObjectInstance Item;
};

struct EquippedWeapon : EquippedItem {};

void __fastcall BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* a1, const EquippedWeapon* a2);

__int64 __fastcall lambda_ed62f482_operator_call(const EquippedWeapon* a1, const EquippedWeapon* a2)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(a1->Item.pObject, a2);
	return 1;
}
}   // namespace ns_lambda_ed62f482_operator_call

// @f4 0x140f90670
namespace ns_BGSAnimationSystemUtils_GlobalSaveGame {
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalSaveGame()
{
    return false;
}
}   // namespace ns_BGSAnimationSystemUtils_GlobalSaveGame

// @f4 0x140f90680
namespace ns_BGSAnimationSystemUtils_GlobalLoadGame {
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalLoadGame()
{
    return false;
}
}   // namespace ns_BGSAnimationSystemUtils_GlobalLoadGame

// @f4 0x140f90850
namespace ns_BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor {
class BSFixedString {
public:
  const char *pData;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  bool operator==(const BSFixedString &rhs) const { return pData == rhs.pData; }
};
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const throw();
};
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

  __forceinline unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) throw() {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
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
  unsigned i = 0;
  if (i >= uinumIdleToLoad)
    return;
  do {
    BSFixedString filename;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, filename);
    if (filenameToLoadA.FindIndex(filename) == ~0u)
      filenameToLoadA.push_back(filename);
  } while (++i < uinumIdleToLoad);
  if (uinumIdleToLoad)
    arActor.spExtraList->SetSavedDynamicIdles(projectName, filenameToLoadA);
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor

// @f4 0x140f90ab0
namespace ns_BGSAnimationSystemUtils_ApplyActiveDynamicIdlesForLoadedActor {
class BSFixedString {
public:
    void* data;

    BSFixedString() throw();
    ~BSFixedString() throw();
};

class ExtraDataList;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    void* vtable;
};

class Actor {
public:
    void* vtable;
    unsigned char padToGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char padToExtraDataList[0xb0];
    ExtraDataList* extraDataList;
};

struct ArenaPage {
    BSFixedString items[32];
    ArenaPage* next;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena) throw();
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page) throw();
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* arena) throw();

class LocalArena {
public:
    void* allocator;
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    LocalArena() {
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

    ~LocalArena() throw() {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(this);
    }
};

static_assert(sizeof(BSFixedString) == 8, "BSFixedString layout");
static_assert(sizeof(ArenaPage) == 0x108, "arena page layout");
static_assert(sizeof(LocalArena) == 0x40, "arena layout");

struct LoadActiveIdlesCapture {
    BSFixedString* projectName;
    LocalArena* arena;
};

struct HkbGraphVisitor {
    LoadActiveIdlesCapture* capture;
};

extern "C" bool ExtraDataList_GetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               LocalArena* arena);
extern "C" bool AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(void* singleton, const BSAnimationGraphManager* manager);
extern "C" void IAnimationGraphManagerHolder_RevertAnimationGraphManager_bool(IAnimationGraphManagerHolder* holder, bool force);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92(const BSAnimationGraphManager* manager,
                               const HkbGraphVisitor* visitor);
extern "C" void ExtraDataList_SetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               const LocalArena* arena);
extern "C" void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
extern "C" int atexit_atonexit(void (*destructor)());
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void* BSTSingletonSDMBase_pinstanceS_89;
extern "C" char string_2;

namespace BGSAnimationSystemUtils {

// src: PC_PDB_2019 0x140f90ab0
void ApplyActiveDynamicIdlesForLoadedActor(Actor& actor,
                                           const BSAnimationGraphManager& manager) {
    LocalArena loadedDynamicIdleA;
    BSFixedString projectName;
    if (ExtraDataList_GetSavedDynamicIdles(actor.extraDataList, &projectName, &loadedDynamicIdleA)) {
        if (AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_89, &manager)) {
            IAnimationGraphManagerHolder_RevertAnimationGraphManager_bool(&actor.graphHolder, false);
        }
        LoadActiveIdlesCapture loadActiveIdles = { &projectName, &loadedDynamicIdleA };
        HkbGraphVisitor myhkbVisitor = { &loadActiveIdles };
        BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92(&manager, &myhkbVisitor);
        loadedDynamicIdleA.Clear(true);
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    ExtraDataList_SetSavedDynamicIdles(actor.extraDataList, &BSFixedString_QEmptyString_empty, &loadedDynamicIdleA);
}

}
}   // namespace ns_BGSAnimationSystemUtils_ApplyActiveDynamicIdlesForLoadedActor

// @f4 0x140f915c0
namespace ns_BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor {
#pragma warning(disable : 4700)

extern "C" {
    bool ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* pExtraDataList, void* pOutArray);
    void ExtraDataList_ClearUnrecoverableSubgraphs(void* pExtraDataList);
    void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4(void* pManager, void* pFunctor);
    void BSTArrayBase_ctor(void* pBase);
    void BSTArrayBase_dtor(void* pBase);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void* pCore);
}

struct BSAnimationGraphManager {
    void** vtable;  // +0
    volatile long refCount;  // +8
};

struct AnimationGraphManagerHolder {
    void* vtable;  // +0
};

struct Actor {
    unsigned char pad0[0x48];
    AnimationGraphManagerHolder IAnimationGraphManagerHolder;  // +0x48
    unsigned char pad1[0xb0];  // +0x50..0xff
    void* spExtraList_pPtr;  // +0x100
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
    BSTSmallArray* savedArray;  // +0
    Actor* actor;               // +8
    unsigned char flag;         // +0x10
};

struct VisithkbGraphFunctor {
    SubBehaviorReleaseFunctor* rFunctor;  // +0
};

typedef bool (*GetGraphMgrImplFn)(AnimationGraphManagerHolder* self, BSAnimationGraphManager** out);
typedef void (*ManagerDtorFn)(BSAnimationGraphManager* self, int flags);

namespace BGSAnimationSystemUtils {

void ReleaseUnrecoverableSubgraphsForLoadedActor(Actor& arActor)  // src: PC_PDB_2019 0x140f915c0
{
    BSTSmallArray savedArray;
    BSTSmallArrayHeapAllocatorCore* core = &savedArray.ExtendedBuffer;
    core->uiAllocSize = 0;
    core->uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(&savedArray.base);
    if (ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(arActor.spExtraList_pPtr, &savedArray))
    {
        BSAnimationGraphManager* graphManager = nullptr;
        BSAnimationGraphManager* v2 = graphManager;
        if (savedArray.base.size != 0)
        {
            bool gotManager = ((GetGraphMgrImplFn*)arActor.IAnimationGraphManagerHolder.vtable)[4](
                &arActor.IAnimationGraphManagerHolder, &graphManager);
            v2 = graphManager;
            if (gotManager)
            {
                SubBehaviorReleaseFunctor releaseFunctor;
                VisithkbGraphFunctor visitFunctor;
                releaseFunctor.actor = &arActor;
                releaseFunctor.savedArray = &savedArray;
                releaseFunctor.flag = 1;
                visitFunctor.rFunctor = &releaseFunctor;
                BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4(graphManager, &visitFunctor);
                v2 = graphManager;
            }
        }
        BSAnimationGraphManager* finalManager = graphManager;
        if (finalManager != nullptr && _InterlockedDecrement(&finalManager->refCount) == 0)
            ((ManagerDtorFn*)finalManager->vtable)[0](finalManager, 1);
        ExtraDataList_ClearUnrecoverableSubgraphs(arActor.spExtraList_pPtr);
    }
    if (savedArray.ExtendedBuffer.uiUsingInternalBuffer != 0 || savedArray.ExtendedBuffer.Buffer.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&savedArray.ExtendedBuffer);
        savedArray.base.size = 0;
    }
    BSTArrayBase_dtor(&savedArray.base);
}

}  // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor

// @f4 0x140f916b0
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils {
class Actor;                           // src: PDB 1.10.155
class IKeywordFormBase;                // src: PDB 1.10.155
class ScrapHeap;                       // src: PDB 1.10.155

struct SubgraphHandle {                // src: PDB 1.10.155
    char pad[16];
};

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
extern "C" bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_2(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    BSScrapArray_IKeywordFormBase* arTargetA,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA);

// BGSAnimationSystemUtils::RequestAnimationSubGraph  // src: PC_PDB_2019 0x140f916b0
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    const IKeywordFormBase* arTarget,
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
        *pSlot = arTarget;
    }

    bool result = BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_2(arActorC, areRole, &targetA, arePriorityC, arSubGraphHandleA);

    if (targetA.allocator.pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate(&targetA.allocator);
        targetA.base.size = 0;
    }
    BSTArrayBase_dtor(&targetA.base);
    return result;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils

// @f4 0x140f91b80
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_4 {
// src: reasoned 0x140f91b80
class TESRace;
class IKeywordFormBase;
class BSFixedString;
struct SubgraphHandle;
struct SubgraphIdentifier;
enum IO_TASK_PRIORITY { IO_DUMMY };
class BSAnimationGraphManager;
template <class T> class BSScrapArray;
template <int N, class T> class BSTSmallArrayX;
template <class T, int N> class BSTSmallArray;
template <class A, class B> struct BSTTuple;
struct BSTObjectArenaHeapAlloc;
template <class T, class A, int N> class BSTObjectArena;
struct BGSAnimationSubGraphDataSingleton { enum Role { R_DUMMY }; };
class Actor {
public:
    TESRace* GetRace() const { return ((TESRace*(*)(const Actor*))(*(void***)this)[0x488 / 8])(this); }
};
typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> Arena;
namespace BGSAnimationSystemUtils {
    bool RequestAnimationSubGraph(const Actor&, const TESRace&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&, Arena*);
    bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
}
bool BGSAnimationSystemUtils::RequestAnimationSubGraph(const Actor& a, const BSAnimationGraphManager& m, const BGSAnimationSubGraphDataSingleton::Role& r, const BSScrapArray<const IKeywordFormBase*>& t, const IO_TASK_PRIORITY& p, BSTSmallArray<SubgraphHandle, 2>& h, BSTSmallArray<SubgraphIdentifier, 2>& i) {
    TESRace* race = a.GetRace();
    if (!race) return false;
    return RequestAnimationSubGraph(a, *race, m, r, t, p, h, i, 0);
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_4

// @f4 0x140f91c10
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_5 {
struct ChunkQueue {
    void* head;
    ~ChunkQueue() throw();
};

struct Owner {
    char pad[0x300];
    void* fallback;
};

struct Pending {
    void* a;
    void* self;
    void* c;
    void* d[2];
    void* e;
    unsigned int f;
    void init() { a = 0; self = &a; c = 0; d[0] = 0; d[1] = 0; e = 0; f = 0; }
};

struct Context {
    ChunkQueue* queue;
    void* p1;
    unsigned int v1;
    Owner* owner;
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
void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3(void* a, Context** f) throw();
void BSTObjectArena_CopyTo_BGSAnimationSystemUtils(ChunkQueue* q, void* p) throw();
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils_2(ChunkQueue* q, void* p) throw();

bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_4(Owner* self, void* p1, void* target, unsigned int* v1,
                   Context* p2, unsigned int* v2, void* p3, void* p4, void* extra)
{
    Frame fr;
    ChunkQueue& queue = fr.queue;
    Context& ctx = fr.ctx;
    BSTObjectArenaScrapAllocBase_ctor(&queue);
    fr.pend.d[0] = 0;
    fr.pend.d[1] = 0;
    fr.pend.self = &fr.pend.a;
    fr.pend.a = 0;
    ctx.queue = &queue;
    ctx.p1 = p1;
    fr.pend.c = 0;
    ctx.v1 = *v1;
    fr.pend.e = 0;
    ctx.p2 = p2;
    fr.pend.f = 0;
    ctx.v2 = *v2;
    ctx.p3 = p3;
    ctx.p4 = p4;
    ctx.owner = self;
    ctx.flag = true;
    ctx.result = false;
    p2 = &ctx;
    BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3(target, &p2);
    bool ok = ctx.result;
    if (ok) {
        if (extra)
            BSTObjectArena_CopyTo_BGSAnimationSystemUtils(&queue, extra);
        else if (self->fallback)
            BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils_2(&queue, self->fallback);
    }
    return ok;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_5

// @f4 0x140f94a80
namespace ns_RunActionOnActorHelper {
class BSAnimationGraphManager;
class NiRefObject;

class BSStringPoolEntry;

class BSFixedString
{
public:
    BSStringPoolEntry* pData;
};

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

struct NiRefObject_1416a7500
{
    virtual void DeleteThis(int flags) = 0;
    long refCount;
};

struct Entry
{
    BSFixedString first;
    BSFixedString second;
    NiRefObject_1416a7500* object;
    bool found;
};

extern "C" uint32_t BSFixedString_QLength(const BSFixedString* str);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void RequestIdleFunctor_ctor(Entry* request, const BSFixedString* key, const BSFixedString* tag, BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* manager);
extern "C" void BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(BSAnimationGraphManager* manager, const Entry* request);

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
                    Entry request;
                    RequestIdleFunctor_ctor(&request, &arActionData.actionName, &arDynamicAnimationFilenameC, &aspManager);
                    BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(aspManager.pPtr, &request);

                    NiRefObject_1416a7500* object = request.object;
                    result = request.found;
                    if (object != 0)
                    {
                        if (_InterlockedDecrement(&object->refCount) == 0)
                            object->DeleteThis(1);
                    }
                    BSFixedString_dtor(&request.second);
                    BSFixedString_dtor(&request.first);
                }
                else if (BSFixedString_QLength(&arDynamicAnimationFilenameC) == 0)
                {
                    uintptr_t* vtable = *(uintptr_t**)&arActionData;
                    result = ((bool (__fastcall *)(TESActionData*))vtable[5])(&arActionData);
                }
            }
        }
        return result;
    }
}
}   // namespace ns_RunActionOnActorHelper

// @f4 0x140f94b80
namespace ns_lambda_b74c0df3_operator_call {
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
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

unsigned char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void*);

unsigned int lambda_b74c0df3_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(&apArg1->k1c8);
	apThis->p0->u0 = (unsigned char)r0;
	return 1;
}
}   // namespace ns_lambda_b74c0df3_operator_call

// @f4 0x140f94bb0
namespace ns_GetReferenceTransformFromContext {
struct GetReferenceTransformFromContext_Info {
    char unknown0[0x3c];
    float value;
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
    virtual void Describe(GetReferenceTransformFromContext_Info* info);

    char unknown8[0x12];
    uint8_t formType;
};

struct GetReferenceTransformFromContext_Node {
    char unknown0[0x380];
    GetReferenceTransformFromContext_Reference* reference;
};

struct GetReferenceTransformFromContext_Holder {
    char unknown0[0x30];
    GetReferenceTransformFromContext_Node* node;
};

struct GetReferenceTransformFromContext_Owner {
    char unknown0[0x80];
    GetReferenceTransformFromContext_Holder* holder;
};

struct GetReferenceTransformFromContext_Source {
    GetReferenceTransformFromContext_Owner* owner;
    GetReferenceTransformFromContext_Holder* holder;

    bool GetReferenceTransformFromContext(void* output);
};

void Actor_GetActorTransform(GetReferenceTransformFromContext_Reference* reference, GetReferenceTransformFromContext_Info* info);
void NI2HKNS_hkQsTransformf_NiTransform(void* output, GetReferenceTransformFromContext_Info* info);

extern float real_3f800000;

// Builds the info for the source's reference and copies it to the output; false when no reference is available.
bool GetReferenceTransformFromContext_Source::GetReferenceTransformFromContext(void* output)
{
    GetReferenceTransformFromContext_Holder* current = holder;
    if (!current) {
        current = owner->holder;
    }
    if (current && current->node) {
        GetReferenceTransformFromContext_Reference* reference = current->node->reference;
        if (reference) {
            GetReferenceTransformFromContext_Info info;
            info.value = real_3f800000;
            GetReferenceTransformFromContext_Reference* typed = reference->formType == 0x41 ? reference : 0;
            if (typed) {
                Actor_GetActorTransform(typed, &info);
                NI2HKNS_hkQsTransformf_NiTransform(output, &info);
                return true;
            }
            reference->Describe(&info);
            NI2HKNS_hkQsTransformf_NiTransform(output, &info);
            return true;
        }
    }
    return false;
}
}   // namespace ns_GetReferenceTransformFromContext

// @f4 0x140f94c70
namespace ns_lambda_1e8539ca_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1e8539ca_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1e8539ca_operator_call

// @f4 0x140f94cf0
namespace ns_lambda_6c67acd5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c67acd5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6c67acd5_operator_call

// @f4 0x140f94d80
namespace ns_lambda_cbe5b994_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbe5b994_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cbe5b994_operator_call

// @f4 0x140f94dd0
namespace ns_lambda_cbe5b994_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbe5b994_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_cbe5b994_helper_func_cdecl

// @f4 0x140f94e50
namespace ns_lambda_8e3da3d6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_8e3da3d6_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_8e3da3d6_operator_call

// @f4 0x140f94e70
namespace ns_lambda_8e3da3d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_8e3da3d6_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_8e3da3d6_helper_func_cdecl

// @f4 0x140f94ee0
namespace ns_lambda_d422b52e_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d422b52e_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_d422b52e_operator_call

// @f4 0x140f94f20
namespace ns_lambda_e679f392_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_e679f392_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_e679f392_operator_call

// @f4 0x140f94f50
namespace ns_lambda_cb91ed30_operator_call {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int lambda_cb91ed30_operator_call(Object* apThis, Arg1* apArg1)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace ns_lambda_cb91ed30_operator_call

// @f4 0x140f94f90
namespace ns_lambda_34fecfe6_operator_call {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int lambda_34fecfe6_operator_call(Object* apThis, Arg1* apArg1)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace ns_lambda_34fecfe6_operator_call

// @f4 0x140f94fe0
namespace ns_lambda_3d08b840_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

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

uint32_t lambda_3d08b840_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_3d08b840_operator_call

// @f4 0x140f95010
namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils(uint64_t *argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  int value3;
  uint64_t value4;

  value2 = *argument1;
  value3 = (int)argument1[6];
  value1 = value2 + 0x300;
  value4 = argument1[5];
  while (value3 != 0) {
    value3 = value3 + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(argument2), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return;
}
}   // namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils

// @f4 0x140f950b0
namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils_2 {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct Chunk300 {
    Elem18 items[0x20];
    Chunk300* next300;
};

struct ChunkIter {
    uint8_t unk00[8];
    Chunk300* curChunk;
    uint8_t unk10[0x20];
    Elem18* cur;
    uint32_t rem;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

void target(ChunkIter* it, void* ctx) {
    Chunk300* chunk = it->curChunk;
    uint32_t rem = it->rem;
    Elem18* cur = it->cur;
    Elem18* end = (Elem18*)((char*)chunk + 0x300);
    while (rem) {
        --rem;
        AIProcess_AddSubGraphIdleManagerRoot(ctx, cur, cur->flag08, &cur->val10);
        ++cur;
        if (cur >= end) {
            chunk = chunk->next300;
            if (chunk) {
                cur = chunk->items;
                end = (Elem18*)((char*)chunk + 0x300);
            }
        }
    }
}
}   // namespace ns_BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils_2

// @f4 0x140f95160
namespace ns_BSCRC32_CRC_short_short_u_int {
// BSCRC32_CRC_short_short_u_int: combines this 16-bit id with a value into a 32-bit key.

struct CombinedKey
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(CombinedKey* a_out, unsigned short a_id, unsigned int a_value);

struct ShortId
{
    unsigned int BSCRC32_CRC_short_short_u_int(unsigned int a_value) const;

    unsigned short id;
};

unsigned int ShortId::BSCRC32_CRC_short_short_u_int(unsigned int a_value) const
{
    CombinedKey key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, id, a_value);
    return key.value;
}
}   // namespace ns_BSCRC32_CRC_short_short_u_int

// @f4 0x140f95180
namespace ns_BSCRC32_CRC_short_short_u_int_BSIntToType_2 {
// BSCRC32_CRC_short_short_u_int_BSIntToType_2: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t BSCRC32_CRC_short_short_u_int_BSIntToType_2(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::BSCRC32_CRC_short_short_u_int_BSIntToType_2(uint32_t seed) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_short_short_u_int_BSIntToType_2

// @f4 0x140f951a0
namespace ns_BSTObjectArena_CopyTo_BGSAnimationSystemUtils {
struct FixedString { const char *text; };
extern FixedString *BSFixedString_ctor_BSFixedString(FixedString *, const FixedString &) throw();
extern void BSFixedString_dtor(FixedString *) throw();
struct Entry {
  FixedString name;
  unsigned char kind;
  void *payload;
  Entry(const Entry &other) {
    BSFixedString_ctor_BSFixedString(&name, other.name);
    kind = other.kind;
    payload = other.payload;
  }
  ~Entry() { BSFixedString_dtor(&name); }
};

struct QueueBlock {
  Entry entries[32];
  QueueBlock *next;
};

struct QueueIterator {
  Entry *entry;
  QueueBlock *block;
  QueueIterator(Entry *p, QueueBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 32) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct BlockQueue {
  QueueBlock *head, **tailLink, *tail, *freeBlocks;
  Entry *write, *read;
  unsigned count;

  void recycle() {
    QueueBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    QueueBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  QueueIterator end() const {
    Entry *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return read == write ? end() : QueueIterator(head ? read : 0, head);
  }
};

extern QueueBlock *BSTObjectArenaHeapAlloc_Allocate(BlockQueue *, unsigned);

struct SourceQueue { void *allocator; BlockQueue entries; };

void BSTObjectArena_CopyTo_BGSAnimationSystemUtils(const SourceQueue &source, BlockQueue &destination) {
  while (destination.count) {
    destination.read->~Entry();
    if (++destination.read >= destination.head->entries + 32)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  QueueIterator it = source.entries.begin();
  QueueIterator end = source.entries.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 32) {
      QueueBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = BSTObjectArenaHeapAlloc_Allocate(&destination, sizeof(QueueBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<Entry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) Entry(*it.entry);
  }
}
}   // namespace ns_BSTObjectArena_CopyTo_BGSAnimationSystemUtils

// @f4 0x140f953e0
namespace ns_BSTArray_CopyTo_BGSAnimationSystemUtils {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;   // 00
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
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
}   // namespace ns_BSTArray_CopyTo_BGSAnimationSystemUtils

// @f4 0x140f954e0
namespace ns_Find_BGSBehaviorRootData_lambda_ed189eb0_BSScrapArrayAllocator_bool {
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
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSBehaviorRootData_lambda_ed189eb0_BSScrapArrayAllocator_bool

// @f4 0x140f95770
namespace ns_BSTObjectArena_ForEach_lambda_34fecfe6 {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTObjectArena_ForEach_lambda_34fecfe6(int64_t argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;
  int value3;
  uint64_t value4;

  value2 = *(uint64_t *)(argument1 + 8);
  value3 = *(int *)(argument1 + 0x38);
  value4 = *(uint64_t *)(argument1 + 0x30);
  value1 = value2 + 0x300;
  while (value3 != 0) {
    value3 = value3 + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(*argument2), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_34fecfe6

// @f4 0x140f95810
namespace ns_BSTObjectArena_ForEach_lambda_cb91ed30 {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct Chunk300 {
    Elem18 items[0x20];
    Chunk300* next300;
};

struct ChunkIter {
    Chunk300* curChunk;
    uint8_t unk08[0x20];
    Elem18* cur;
    uint32_t rem;
};

struct Ctx {
    void* ptr0;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

// src: PC_PDB_2019 0x140f95810
uint32_t target(ChunkIter* it, Ctx* ctx) {
    Chunk300* chunk = it->curChunk;
    uint32_t rem = it->rem;
    Elem18* cur = it->cur;
    Elem18* end = (Elem18*)((char*)chunk + 0x300);
    while (rem) {
        --rem;
        AIProcess_AddSubGraphIdleManagerRoot(ctx->ptr0, cur, cur->flag08, &cur->val10);
        ++cur;
        if (cur >= end) {
            chunk = chunk->next300;
            if (chunk) {
                cur = chunk->items;
                end = (Elem18*)((char*)chunk + 0x300);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_cb91ed30

// @f4 0x140f95b30
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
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

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils

// @f4 0x140f95c50
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2

// @f4 0x140f95d70
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorLoadingFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorLoadingFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_3

// @f4 0x140f95e90
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_4

// @f4 0x140f95fb0
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int lambda_c2acaa92_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92(Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = lambda_c2acaa92_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92

// @f4 0x140f960d0
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int lambda_c2df9635_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635(Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = lambda_c2df9635_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635

// @f4 0x140f96260
namespace ns_BSTScatterTableBase_KillTable_BGSAnimationSystemUtils {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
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

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;

    ~RefCountedPtr()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_BGSAnimationSystemUtils(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAnimationSystemUtils

// @f4 0x140f96350
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_6 {
struct SubGraphData;
struct SubgraphHandle;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned ChunkSize> class BSTObjectArena {
public:
    bool empty() const { return size == 0; }

private:
    char beforeSize[0x38];
    uint32_t size;
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphDataArena;
typedef BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> SubgraphHandleArena;

class AIProcess;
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

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(const BSAnimationGraphManager* manager, const SubgraphGraphVisitor& visitor);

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
    BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(&manager, visitor);
    return request.attachedSubgraph;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_6

// @f4 0x140f963f0
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_7 {
struct SearchList
{
	uint8_t  unk00[0x38];
	uint32_t count;  // 38
};

struct SearchContext
{
	SearchList* list;     // 00
	void*       owner;    // 08
	void*       extra;    // 10
	uint32_t    handle;   // 18
	bool        visited;  // 1C
	bool        found;    // 1D
};

struct SearchFunctor
{
	SearchContext* context;
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2(void* a_root, SearchFunctor& a_functor);

class SearchOwner
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void* Unk091();  // 488

	bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_5(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra);

	uint8_t unk008[0x2F8];
	void*   unk300;  // 300
};

bool SearchOwner::BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_5(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra)
{
	if (!Unk091() || !a_list->count)
		return false;
	SearchContext context = { a_list, unk300, a_extra, *a_handle, false, false };
	SearchFunctor functor = { &context };
	BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils_2(a_root, functor);
	return context.found;
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils_7

// @f4 0x140f966d0
namespace ns_BSTObjectArena_ctor_BGSAnimationSystemUtils {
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

void* BSTObjectArena_ctor_BGSAnimationSystemUtils(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BGSAnimationSystemUtils

// @f4 0x140f96710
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

// @f4 0x140f96750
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

// @f4 0x140f96a30
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils {
void BSFixedString_ctor_BSFixedString_2(void* dest, const void* source); // copies a fixed string

// src: reasoned
struct Entry
{
    Entry(const Entry& other);

    uint8_t name[8]; // 0x00
    bool    flag;    // 0x08
    void*   data;    // 0x10
};

// Copy constructor.
Entry::Entry(const Entry& other)
{
    BSFixedString_ctor_BSFixedString_2(name, other.name);
    flag = other.flag;
    data = other.data;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils

// @f4 0x140f96a70
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_2 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* unk00;
    uint8_t unk08;
    uint64_t unk10;
};

extern "C" BSFixedString* BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier(BSFixedString* self, const BSFixedString* other)
{
    BSFixedString_ctor_BSFixedString(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BGSAnimationSystemUtils_2

// @f4 0x140f96ab0
namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BSTTuple_BSFixedString_bool_SubgraphIdentifier {
struct Part
{
    void* a;
};

Part* BSFixedString_ctor_BSFixedString(Part* self, const Part* src);

struct Entry
{
    Part name;    // 0x00
    uint8_t flag;           // 0x08
    uint64_t value;         // 0x10
};

Entry* BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BSTTuple_BSFixedString_bool_SubgraphIdentifier(Entry* self, const Entry* src, const uint64_t* value)
{
    BSFixedString_ctor_BSFixedString(&self->name, &src->name);
    self->flag = src->flag;
    self->value = *value;
    return self;
}
}   // namespace ns_BSTTuple_BSTTuple_BSFixedString_bool_SubgraphIdentifier_ctor_BSTTuple_BSFixedString_bool_SubgraphIdentifier

// @f4 0x140f96af0
namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils {
extern "C" {
    void BSFixedString_ctor_BSFixedString_2(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

TargetObject* BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils(TargetObject* self, SourceObject* src) {
    BSFixedString_ctor_BSFixedString_2(self);
    uint8_t val = src->unk_field_8;
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils

// @f4 0x140f96b20
namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_2 {
uint64_t BSFixedString_ctor_BSFixedString();

uint64_t BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_2(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_BSFixedString();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace ns_BSTTuple_BSFixedString_bool_ctor_BGSAnimationSystemUtils_2

// @f4 0x140f96b50
namespace ns_BSTTuple_BSFixedString_bool_ctor_BSFixedString_bool {
extern "C" {
    void BSFixedString_ctor_BSFixedString(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTTuple_BSFixedString_bool_ctor_BSFixedString_bool(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_BSFixedString(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_bool_ctor_BSFixedString_bool

// @f4 0x140f96c80
namespace ns_BSAnimationGraphEvent_ctor_BSFixedString_BSFixedString_int64 {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSAnimationGraphEvent_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg4;
    BSFixedString_ctor_BSFixedString((arg1 + 8), arg2);
    BSFixedString_ctor_BSFixedString(arg1 + 0x10, arg3);
    return arg1;
}
}   // namespace ns_BSAnimationGraphEvent_ctor_BSFixedString_BSFixedString_int64

// @f4 0x140f96cc0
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

extern LimbIKUtility* BSTSingletonSDMBase_pinstanceS_300;

void BSIRagdollDriverSingleton_ctor(UtilityBase* base);

LimbIKUtility* BSRagdollDriverInterface_ctor(LimbIKUtility* object)
{
    BSIRagdollDriverSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    BSTSingletonSDMBase_pinstanceS_300 = part ? (LimbIKUtility*)(part - 1) : 0;
    object->base.vtable = BSRagdollDriverInterface_vftable;
    return object;
}
}   // namespace ns_BSRagdollDriverInterface_ctor

// @f4 0x140f96e60
namespace ns_BSTObjectArena_dtor_BGSAnimationSystemUtils {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t pad08[2]; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BGSAnimationSystemUtils

// @f4 0x140f96f80
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint64_t pad[2]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140f970b0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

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
namespace ns_BSTObjectDictionary_dtor_BGSAnimationSystemUtils {
extern "C" void BSTScatterTableBase_KillTable_BGSAnimationSystemUtils(void* self, const void* param, uint8_t flag);
extern "C" void* PreloadResponsesInitializationPolicy_vftable;
extern "C" void* ResponseDefinitionMissPolicy_vftable;
extern "C" void* BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_294;

extern "C" void BSTObjectDictionary_dtor_BGSAnimationSystemUtils(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_KillTable_BGSAnimationSystemUtils(p + 0x20, &BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils, 1);
    *reinterpret_cast<void**>(p + 8) = &PreloadResponsesInitializationPolicy_vftable;
    *reinterpret_cast<void**>(p) = &ResponseDefinitionMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_294 = 0;
}
}   // namespace ns_BSTObjectDictionary_dtor_BGSAnimationSystemUtils

// @f4 0x140f97220
namespace ns_BSTObjectDictionary_dtor_BGSAnimationSystemUtils_2 {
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
extern HandlerRegistry* BSTSingletonSDMBase_pinstanceS_297;

void BSTScatterTableKernel_NoOpFunctor_ActorEventSystem_2(const char* const& name, HandlerFunctor*& handler);
void BSTScatterTableBase_KillTable_ActorEventSystem_2(HandlerEntryTable* table, EntryCleanup cleanup, bool releaseStorage);

void BSTObjectDictionary_dtor_BGSAnimationSystemUtils_2(HandlerRegistry* registry)
{
    BSTScatterTableBase_KillTable_ActorEventSystem_2(&registry->entries, BSTScatterTableKernel_NoOpFunctor_ActorEventSystem_2, true);
    registry->initializationPolicyVtable = NoInitializationPolicy_vftable;
    registry->missPolicyVtable = HandlerCreationMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_297 = 0;
}
}   // namespace ns_BSTObjectDictionary_dtor_BGSAnimationSystemUtils_2

// @f4 0x140f97290
namespace ns_BSTScatterTableEntry_dtor_BGSAnimationSystemUtils {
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

void BSTScatterTableEntry_dtor_BGSAnimationSystemUtils(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSAnimationSystemUtils

// @f4 0x140f974b0
namespace ns_SubgraphDataLoadingFunctor_operator_call {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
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
  SubgraphHandle() throw() { SubgraphHandle_ctor_void(); }
  void SubgraphHandle_ctor_void() throw();
};
struct SubgraphIdentifier {
  uint64_t ulIdentifier;
  SubgraphIdentifier() throw() { SubgraphIdentifier_ctor_void(); }
  void SubgraphIdentifier_ctor_void() throw();
};
class BGSKeyword;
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
  void *pSwapData;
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
extern BSBehaviorGraphSwapSingleton *BSTSingletonSDMBase_pinstanceS_100;
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &,
                                   SubgraphIdentifier &) throw();
}
extern bool BSTArray_CopyTo_BGSAnimationSystemUtils(const SubGraphArray<BSFixedString> *,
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
        BSTArray_CopyTo_BGSAnimationSystemUtils(&graph.AnimationPathA, animationPathA);
        if (BSTSingletonSDMBase_pinstanceS_100->InitializeSubGraph(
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

// @f4 0x140f979b0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils

// @f4 0x140f97a10
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_2 {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_2(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_BSTSmallArray_SubgraphHandle_2_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_2

// @f4 0x140f97a70
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_3 {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorLoadingFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_3(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorLoadingFunctor_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_3

// @f4 0x140f97ad0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_4 {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_4(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSAnimationSystemUtils_4

// @f4 0x140f97b30
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call {
struct ActionString;
struct Graph {
    char pad[0x1c8];
    char character[8];
};
struct GraphPtr {
    Graph* pPtr;
};

extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(Graph*);
extern "C" ActionString* BShkbAnimationGraph_GetProjectNameImpl(Graph*);
extern "C" bool BShkbUtils_GetActiveDynamicIdlesForCharacter(void*, void*);
extern "C" void BSFixedString_operator_assign_BSFixedString(void*, ActionString*);
extern void* BShkbAnimationGraph_GraphTypeName;

struct Captures {
    void* name;
    void* idles;
};

struct Functor {
    Captures* pCaptures;
    int operator()(const GraphPtr& aspGraph) const;
};

// src: PC_PDB_2019 0x140f97b30
int Functor::operator()(const GraphPtr& aspGraph) const
{
    int result = 1;
    if (aspGraph.pPtr) {
        void* r8 = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr);
        void* rax = BShkbAnimationGraph_GraphTypeName;
        if (*(void**)r8 == rax) {
            Graph* graph = aspGraph.pPtr;
            Captures* captures = pCaptures;
            BSFixedString_operator_assign_BSFixedString(captures->name, BShkbAnimationGraph_GetProjectNameImpl(graph));
            BShkbUtils_GetActiveDynamicIdlesForCharacter((char*)graph + 0x1c8, captures->idles);
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call

// @f4 0x140f97bb0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call {
extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* self);
extern "C" char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void* self);
extern "C" void* BShkbAnimationGraph_GraphTypeName;

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call(void** self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*reinterpret_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = *arg;
            void* b = *self;
            char result = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(reinterpret_cast<uint8_t*>(a) + 0x1C8);
            *reinterpret_cast<char*>(*reinterpret_cast<void**>(b)) = result;
        }
    }
    return 1;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_b74c0df3_operator_call

// @f4 0x140f97c00
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int lambda_c2acaa92_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = lambda_c2acaa92_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2acaa92_operator_call

// @f4 0x140f97c60
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int lambda_c2df9635_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = lambda_c2df9635_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_c2df9635_operator_call

// @f4 0x140f97fb0
namespace ns_SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils {
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator() (src: PC_PDB_2019 0x140f97fb0), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SubgraphIdentifier
{
    void SubgraphIdentifier_ctor_void(); // SubgraphIdentifier::SubgraphIdentifier
    unsigned __int64 uiIdentifier;
};
struct SubgraphHandle { unsigned __int64 uiHandle; };

class BShkbAnimationGraph;
class BSBehaviorGraphSwapSingleton
{
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& arGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, bool abFlag);
};
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100; // BSBehaviorGraphSwapSingleton::pinstance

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
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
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

struct SubBehaviorReleaseFunctor_140f97fb0
{
    BSContainer::ForEachResult SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(BShkbAnimationGraph& arAnimGraphC);
    HandleArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >* pHandles;  // +0x00
    Actor* pActor;                                                                    // +0x08
    bool bFlag;                                                                       // +0x10
};

BSContainer::ForEachResult SubBehaviorReleaseFunctor_140f97fb0::SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    identifier.SubgraphIdentifier_ctor_void();
    unsigned int i = 0;
    while (i < pHandles->size && identifier.uiIdentifier == 0)
    {
        if (BSTSingletonSDMBase_pinstanceS_100->ReleaseSubGraph(arAnimGraphC, pHandles->Data()[i], identifier, bFlag))
        {
            pHandles->RemoveFast(i, 1);
            if (pActor->pCurrentProcess)
                pActor->pCurrentProcess->RemoveSubGraphIdleManagerRoot(identifier);
        }
        else
            ++i;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_SubBehaviorReleaseFunctor_operator_call_BGSAnimationSystemUtils

// @f4 0x140f99010
namespace ns_BSTScatterTableDefaultHashPolicy_short_Hash {
uint64_t BSCRC32_GenerateCRC_u_int_u_int_u_int(uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_short_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    BSCRC32_GenerateCRC_u_int_u_int_u_int(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_short_Hash

// @f4 0x140f99060
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_294;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_178;
Singleton* BSTObjectDictionary_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils()
{
    if (!BSTSingletonSDMBase_pinstanceS_294)
        BSTSingletonSDMBase_pinstanceS_294 = BSTObjectDictionary_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_178);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils

// @f4 0x140f990a0
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_2 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_89;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_172;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_2()
{
    if (!BSTSingletonSDMBase_pinstanceS_89)
        BSTSingletonSDMBase_pinstanceS_89 = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_172);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_2

// @f4 0x140f990d0
namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_296;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_296)
        BSTSingletonSDMBase_pinstanceS_296 = AnimationGraph_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140f99100
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_108;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_174;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_108)
        BSTSingletonSDMBase_pinstanceS_108 = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_174);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_3

// @f4 0x140f99130
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_298;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_173;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_298)
        BSTSingletonSDMBase_pinstanceS_298 = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_173);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_4

// @f4 0x140f99160
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_109;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_109)
        BSTSingletonSDMBase_pinstanceS_109 = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_5

// @f4 0x140f99190
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_299;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_175;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_299)
        BSTSingletonSDMBase_pinstanceS_299 = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_175);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_6

// @f4 0x140f991c0
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_7 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_68;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_176;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_7()
{
    if (!BSTSingletonSDMBase_pinstanceS_68)
        BSTSingletonSDMBase_pinstanceS_68 = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_176);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_7

// @f4 0x140f991f0
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_8 {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_300;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;

extern "C" void BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_8()
{
    if (BSTSingletonSDMBase_pinstanceS_300 == nullptr) {
        void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        BSTSingletonSDMBase_pinstanceS_300 = obj;
        BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSystemUtils_8

// @f4 0x140f99240
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils {
struct FormRegistry;
struct Form;

extern FormRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_178;
extern Form* BSTSingletonSDMBase_pinstanceS_294;
extern Form* BSTObjectDictionary_ctor(FormRegistry* registry);

void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils() {
    if (!BSTSingletonSDMBase_pinstanceS_294) {
        BSTSingletonSDMBase_pinstanceS_294 = BSTObjectDictionary_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_178);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils

// @f4 0x140f99270
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_2 {
union State
{
    volatile __int64 value;
    uint32_t halves[2];
};

extern void* BSTSingletonSDMBase_pinstanceS_297;
extern unsigned char BSTObjectDictionary_vftable[];
extern unsigned char BSTObjectDictionary_vftable_2[];
extern unsigned char BSTScatterTableKernel_deadbeef_252[];
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_177;
extern void* cBuffer_8_BGSAnimationSystemUtils;
extern void* cBuffer_36_BGSAnimationSystemUtils;
extern uint32_t cBuffer_44_BGSAnimationSystemUtils;
extern volatile uint32_t cBuffer_76_BGSAnimationSystemUtils;
extern void* cBuffer_48_BGSAnimationSystemUtils;
extern void* cBuffer_64;
extern State cBuffer_72_BGSAnimationSystemUtils;

void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_2(void)
{
    if (BSTSingletonSDMBase_pinstanceS_297 == nullptr) {
        __int64 zero = 0;
        void* v1 = BSTObjectDictionary_vftable;
        void* v2 = &BSTSingletonSDMOpStaticBuffer_cBuffer_177;
        void* v4 = BSTScatterTableKernel_deadbeef_252;
        BSTSingletonSDMOpStaticBuffer_cBuffer_177 = v1;
        BSTSingletonSDMBase_pinstanceS_297 = v2;
        cBuffer_8_BGSAnimationSystemUtils = BSTObjectDictionary_vftable_2;
        cBuffer_72_BGSAnimationSystemUtils.halves[0] = (uint32_t)zero;
        cBuffer_48_BGSAnimationSystemUtils = v4;
        cBuffer_36_BGSAnimationSystemUtils = (void*)zero;
        cBuffer_44_BGSAnimationSystemUtils = (uint32_t)zero;
        cBuffer_64 = (void*)zero;
        cBuffer_76_BGSAnimationSystemUtils = (uint32_t)zero;
        cBuffer_72_BGSAnimationSystemUtils.value;
        BSTSingletonSDMBase_pinstanceS_297 = v2;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_2

// @f4 0x140f992f0
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_3 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_89;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_172;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_3()
{
    if (!BSTSingletonSDMBase_pinstanceS_89)
        BSTSingletonSDMBase_pinstanceS_89 = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_172);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_3

// @f4 0x140f99320
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_4 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_296;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_4()
{
    if (!BSTSingletonSDMBase_pinstanceS_296)
        BSTSingletonSDMBase_pinstanceS_296 = AnimationGraph_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_4

// @f4 0x140f99350
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_5 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_108;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_174;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_5()
{
    if (!BSTSingletonSDMBase_pinstanceS_108)
        BSTSingletonSDMBase_pinstanceS_108 = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_174);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_5

// @f4 0x140f99380
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_6 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_298;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_173;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_6()
{
    if (!BSTSingletonSDMBase_pinstanceS_298)
        BSTSingletonSDMBase_pinstanceS_298 = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_173);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_6

// @f4 0x140f993b0
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_7 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_109;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_7()
{
    if (!BSTSingletonSDMBase_pinstanceS_109)
        BSTSingletonSDMBase_pinstanceS_109 = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_7

// @f4 0x140f993e0
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_8 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_299;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_175;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_8()
{
    if (!BSTSingletonSDMBase_pinstanceS_299)
        BSTSingletonSDMBase_pinstanceS_299 = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_175);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_8

// @f4 0x140f99410
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_9 {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_68;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_176;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_9()
{
    if (!BSTSingletonSDMBase_pinstanceS_68)
        BSTSingletonSDMBase_pinstanceS_68 = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_176);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_9

// @f4 0x140f99440
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_10 {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_300;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;

extern "C" void BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_10()
{
    if (BSTSingletonSDMBase_pinstanceS_300 == nullptr) {
        void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        BSTSingletonSDMBase_pinstanceS_300 = obj;
        BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSystemUtils_10

// @f4 0x140f99490
namespace ns_AnimationFileManagerSingleton_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_89;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_172;
extern void* IAnimationClipLoaderSingleton_pInstance;

void* AnimationFileManagerSingleton_ctor(void* aManager);

void AnimationFileManagerSingleton_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_89 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_89 = AnimationFileManagerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_172);
    }
    IAnimationClipLoaderSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_89;
}
}   // namespace ns_AnimationFileManagerSingleton_InitSDM

// @f4 0x140f994c0
namespace ns_BSAlignBoneModifierInterface_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_108;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_174;
extern void* BSIAlignBoneModifierSingleton_pInstanceS;

void* BSAlignBoneModifierInterface_ctor(void* aManager);

void BSAlignBoneModifierInterface_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_108 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_108 = BSAlignBoneModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_174);
    }
    BSIAlignBoneModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_108;
}
}   // namespace ns_BSAlignBoneModifierInterface_InitSDM

// @f4 0x140f994f0
namespace ns_BSDirectAtModifierInterface_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_173[];
extern void* BSTSingletonSDMBase_pinstanceS_298;
extern void* BSIDirectAtModifierSingleton_pInstanceS;

void* BSDirectAtModifierInterface_ctor(const void* source);

void BSDirectAtModifierInterface_InitSDM()
{
    void* instance = BSTSingletonSDMBase_pinstanceS_298;
    if (instance == 0)
    {
        instance = BSDirectAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_173);
        BSTSingletonSDMBase_pinstanceS_298 = instance;
    }
    BSIDirectAtModifierSingleton_pInstanceS = instance;
}
}   // namespace ns_BSDirectAtModifierInterface_InitSDM

// @f4 0x140f99520
namespace ns_BSLookAtModifierInterface_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_109;
extern void* BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
extern void* BSILookAtModifierSingleton_pInstanceS;

void* BSLookAtModifierInterface_ctor(void* aManager);

void BSLookAtModifierInterface_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_109 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_109 = BSLookAtModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
    }
    BSILookAtModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_109;
}
}   // namespace ns_BSLookAtModifierInterface_InitSDM

// @f4 0x140f99550
namespace ns_BSPassByTargetTriggerModifierInterface_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_299;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_175;
extern void* BSIPassByTargetTriggerModifierSingleton_pInstanceS;

void* BSPassByTargetTriggerModifierInterface_ctor(void* aManager);

void BSPassByTargetTriggerModifierInterface_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_299 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_299 = BSPassByTargetTriggerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_175);
    }
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_299;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_InitSDM

// @f4 0x140f99580
namespace ns_BSRagdollContactListenerModifierInterface_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_68;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_176;
extern void* BSIRagdollContactListenerModifierSingleton_pInstanceS;

void* BSRagdollContactListenerModifierInterface_ctor(void* aManager);

void BSRagdollContactListenerModifierInterface_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_68 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_68 = BSRagdollContactListenerModifierInterface_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_176);
    }
    BSIRagdollContactListenerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_68;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_InitSDM

// @f4 0x140f995b0
namespace ns_BSRagdollDriverInterface_InitSDM {
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_300;
extern "C" void* BSIRagdollDriverSingleton_pInstanceS;
extern "C" char BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);

extern "C" void BSRagdollDriverInterface_InitSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_300;
    if (p == nullptr) {
        char* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSIRagdollDriverSingleton_ctor(obj);
        *reinterpret_cast<void**>(obj) = &BSRagdollDriverInterface_vftable;
        BSTSingletonSDMBase_pinstanceS_300 = obj;
        BSIRagdollDriverSingleton_pInstanceS = obj;
        return;
    }
    BSIRagdollDriverSingleton_pInstanceS = p;
}
}   // namespace ns_BSRagdollDriverInterface_InitSDM

// @f4 0x140f99620
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* BSTSingletonSDMBase_pinstanceS_294_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_294_global) {
        BSTSingletonSDMBase_pinstanceS_294_global->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_294_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils

// @f4 0x140f99650
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_2 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* BSTSingletonSDMBase_pinstanceS_297_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_297_global) {
        BSTSingletonSDMBase_pinstanceS_297_global->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_297_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_2

// @f4 0x140f99680
namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_296;
void AnimationGraph_dtor(void*);

void BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_296 != 0)
    {
        AnimationGraph_dtor(BSTSingletonSDMBase_pinstanceS_296);
        BSTSingletonSDMBase_pinstanceS_296 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_AnimationGraph_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140f996b0
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_3 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* BSTSingletonSDMBase_pinstanceS_108_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSAlignBoneModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_108_global) {
        BSTSingletonSDMBase_pinstanceS_108_global->~BSAlignBoneModifierInterface();
        BSTSingletonSDMBase_pinstanceS_108_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_3

// @f4 0x140f996e0
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_4 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* BSTSingletonSDMBase_pinstanceS_298_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSDirectAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_298_global) {
        BSTSingletonSDMBase_pinstanceS_298_global->~BSDirectAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_298_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_4

// @f4 0x140f99710
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_5 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* BSTSingletonSDMBase_pinstanceS_109_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSLookAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_109_global) {
        BSTSingletonSDMBase_pinstanceS_109_global->~BSLookAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_109_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_5

// @f4 0x140f99740
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_6 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_299_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSPassByTargetTriggerModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_299_global) {
        BSTSingletonSDMBase_pinstanceS_299_global->~BSPassByTargetTriggerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_299_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_6

// @f4 0x140f99770
namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_7 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* BSTSingletonSDMBase_pinstanceS_300_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_300_global) {
        BSTSingletonSDMBase_pinstanceS_300_global->~Anonymous_namespace_BSRagdollDriverInterface();
        BSTSingletonSDMBase_pinstanceS_300_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSAnimationSystemUtils_7

// @f4 0x140f997a0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* BSTSingletonSDMBase_pinstanceS_294_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_294_global) {
        BSTSingletonSDMBase_pinstanceS_294_global->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_294_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils

// @f4 0x140f997d0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_2 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* BSTSingletonSDMBase_pinstanceS_297_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_297_global) {
        BSTSingletonSDMBase_pinstanceS_297_global->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        BSTSingletonSDMBase_pinstanceS_297_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_2

// @f4 0x140f99800
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_3 {
extern void* BSTSingletonSDMBase_pinstanceS_296;
void AnimationGraph_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils()
{
    if (BSTSingletonSDMBase_pinstanceS_296 != 0)
    {
        AnimationGraph_dtor(BSTSingletonSDMBase_pinstanceS_296);
        BSTSingletonSDMBase_pinstanceS_296 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_3

// @f4 0x140f99830
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_4 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* BSTSingletonSDMBase_pinstanceS_108_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>
struct BSAlignBoneModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_108_global) {
        BSTSingletonSDMBase_pinstanceS_108_global->~BSAlignBoneModifierInterface();
        BSTSingletonSDMBase_pinstanceS_108_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_4

// @f4 0x140f99860
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_5 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* BSTSingletonSDMBase_pinstanceS_298_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>
struct BSDirectAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_298_global) {
        BSTSingletonSDMBase_pinstanceS_298_global->~BSDirectAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_298_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_5

// @f4 0x140f99890
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_6 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* BSTSingletonSDMBase_pinstanceS_109_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>
struct BSLookAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_109_global) {
        BSTSingletonSDMBase_pinstanceS_109_global->~BSLookAtModifierInterface();
        BSTSingletonSDMBase_pinstanceS_109_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_6

// @f4 0x140f998c0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_7 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_299_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>
struct BSPassByTargetTriggerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_299_global) {
        BSTSingletonSDMBase_pinstanceS_299_global->~BSPassByTargetTriggerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_299_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_7

// @f4 0x140f998f0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_8 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* BSTSingletonSDMBase_pinstanceS_300_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSRagdollDriverInterface>>>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_300_global) {
        BSTSingletonSDMBase_pinstanceS_300_global->~Anonymous_namespace_BSRagdollDriverInterface();
        BSTSingletonSDMBase_pinstanceS_300_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSystemUtils_8

// @f4 0x140f99920
namespace ns_BSAlignBoneModifierInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_108;
extern "C" uint64_t BSIAlignBoneModifierSingleton_pInstanceS;

extern "C" void BSAlignBoneModifierInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_108;
    BSIAlignBoneModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_108 = nullptr;
    }
}
}   // namespace ns_BSAlignBoneModifierInterface_KillSDM

// @f4 0x140f99960
namespace ns_BSDirectAtModifierInterface_KillSDM {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_298; // static buffer instance pointer
extern unsigned __int64 BSIDirectAtModifierSingleton_pInstanceS; // singleton instance pointer

// src: PDB 1.10.155 — BSIDirectAtModifierSingleton
struct BSIDirectAtModifierSingleton
{
    virtual ~BSIDirectAtModifierSingleton() {}
};

void BSDirectAtModifierInterface_KillSDM()
{
    BSIDirectAtModifierSingleton* instance = (BSIDirectAtModifierSingleton*)BSTSingletonSDMBase_pinstanceS_298;
    BSIDirectAtModifierSingleton_pInstanceS = 0;
    if (instance != nullptr)
    {
        instance->~BSIDirectAtModifierSingleton();
        BSTSingletonSDMBase_pinstanceS_298 = 0;
    }
}
}   // namespace ns_BSDirectAtModifierInterface_KillSDM

// @f4 0x140f999a0
namespace ns_BSLookAtModifierInterface_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_109;  // the cached result
extern void* BSILookAtModifierSingleton_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_109). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSLookAtModifierInterface_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_109;
    BSILookAtModifierSingleton_pInstanceS = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        BSTSingletonSDMBase_pinstanceS_109 = 0;
    }
}
}   // namespace ns_BSLookAtModifierInterface_KillSDM

// @f4 0x140f999e0
namespace ns_BSPassByTargetTriggerModifierInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_299;
extern "C" uint64_t BSIPassByTargetTriggerModifierSingleton_pInstanceS;

extern "C" void BSPassByTargetTriggerModifierInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_299;
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_299 = nullptr;
    }
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_KillSDM

// @f4 0x140f99a20
namespace ns_BSRagdollDriverInterface_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_300;
extern "C" uint64_t BSIRagdollDriverSingleton_pInstanceS;

extern "C" void BSRagdollDriverInterface_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_300;
    BSIRagdollDriverSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        BSTSingletonSDMBase_pinstanceS_300 = nullptr;
    }
}
}   // namespace ns_BSRagdollDriverInterface_KillSDM

// @f4 0x140f99a60
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils

// @f4 0x140f99d40
namespace ns_BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils

// @f4 0x140f99dc0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils_2 {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils_2(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils_2

// @f4 0x140f99e40
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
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

// @f4 0x140f99ed0
namespace ns_BSTObjectArena_Reserve_BGSAnimationSystemUtils {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_BGSAnimationSystemUtils(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 768) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 768);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 776);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 768) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 768;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 24;
    return res;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSAnimationSystemUtils

// @f4 0x140f99f60
namespace ns_BSTObjectArena_Reserve_BGSAnimationSystemUtils_2 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BGSAnimationSystemUtils_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x300) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSAnimationSystemUtils_2

// @f4 0x140f99ff0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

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

// @f4 0x140f9a0f0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct StringArray {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    BSFixedString* data; // 08
    uint32_t size;       // 10
    uint32_t IsInline() const { return capacity >> 31; }
    BSFixedString* Data() { return IsInline() ? (BSFixedString*)&data : data; }
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(StringArray* array, uint32_t newSize, uint32_t itemSize, uint32_t alignment);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(StringArray* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils(StringArray* array, uint32_t first, uint32_t count);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems(StringArray* array, uint32_t first, uint32_t count);

bool BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize(StringArray* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->Data()) {
            uint32_t count = array->size;
            BSFixedString* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    p->~BSFixedString();
                    ++p;
                    --n;
                } while (n);
            }
            array->size = 0;
        }
    } else {
        uint32_t size = array->size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTSmallArrayHeapAllocatorCore_Allocate(array, newSize, 8, 8);
                else
                    ok = BSTSmallArrayHeapAllocatorCore_Reallocate(array, newSize, size, 0, 0, 8, 8);
                if (ok)
                    BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils(array, array->size, newSize - array->size);
            } else if (newSize < size) {
                BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems(array, newSize, size - newSize);
            } else {
                BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils(array, array->size, newSize - array->size);
            }
        }
    }
    if (ok)
        array->size = newSize;
    return ok;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x140f9a200
namespace ns_BSRagdollDriverInterface_TransformCharacterWorldSpacePoseToWorldSpaceImpl {
void BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(void* first, void* second, uint32_t third);

// Forwards to BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace without the object pointer.
void BSRagdollDriverInterface_TransformCharacterWorldSpacePoseToWorldSpaceImpl(void* self, void* first, void* second, uint32_t third)
{
    BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(first, second, third);
}
}   // namespace ns_BSRagdollDriverInterface_TransformCharacterWorldSpacePoseToWorldSpaceImpl

// @f4 0x140f9a220
namespace ns_BSRagdollDriverInterface_TransformWorldSpacePoseToCharacterWorldSpaceImpl {
void BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(unsigned __int64, unsigned __int64, unsigned int);

void BSRagdollDriverInterface_TransformWorldSpacePoseToCharacterWorldSpaceImpl(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace ns_BSRagdollDriverInterface_TransformWorldSpacePoseToCharacterWorldSpaceImpl

// @f4 0x140f9a240
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_begin {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint32_t unknown010;
};

uint64_t* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_begin(Object* object, uint64_t* result)
{
    if (object->unknown010 == 0)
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

// @f4 0x140f9a270
namespace ns_BSTObjectArena_begin_void_BGSAnimationSystemUtils {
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
}   // namespace ns_BSTObjectArena_begin_void_BGSAnimationSystemUtils

// @f4 0x142ab3900
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAnimationSystemUtils

// @f4 0x142ab3930
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAnimationSystemUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAnimationSystemUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAnimationSystemUtils

// @f4 0x142ab3940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils

// @f4 0x142ab3950
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2

// @f4 0x142ab3960
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3

// @f4 0x142ab3970
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4

// @f4 0x142ab3980
namespace ns_init_AnimationVariableIDNames {
struct FixedString { const char* value; };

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

// @f4 0x142ab3c40
namespace ns_init_DEG_15_BGSAnimationSystemUtils {
extern float DEG_1_BGSAnimationSystemUtils;
extern float DEG_15_BGSAnimationSystemUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSAnimationSystemUtils()
{
    DEG_15_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSAnimationSystemUtils

// @f4 0x142ab3c60
namespace ns_init_DEG_1_BGSAnimationSystemUtils {
extern float DEG_TO_RAD_BGSAnimationSystemUtils;
extern float DEG_1_BGSAnimationSystemUtils;

void init_DEG_1_BGSAnimationSystemUtils()
{
    DEG_1_BGSAnimationSystemUtils = DEG_TO_RAD_BGSAnimationSystemUtils;
}
}   // namespace ns_init_DEG_1_BGSAnimationSystemUtils

// @f4 0x142ab3c80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSystemUtils {
extern unsigned char EmptyIdentifierSC_BGSAnimationSystemUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSystemUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAnimationSystemUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAnimationSystemUtils

// @f4 0x142ab3c90
namespace ns_init_bUseContoursToControlSpeedS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseContoursToControlSpeedS_2;   // INISetting "bUseContoursToControlSpeeds:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseContoursToControlSpeedS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseContoursToControlSpeeds:Animation": registers it with the INISettingCollection.
// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at bUseContoursToControlSpeedS_2)
void InitINISetting_bUseContoursToControlSpeeds_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseContoursToControlSpeedS_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseContoursToControlSpeedS);
}
}   // namespace ns_init_bUseContoursToControlSpeedS

// @f4 0x142ab3cf0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils {
extern float fHk2BSScaleSC_BGSAnimationSystemUtils;
extern float fBS2HkScaleSC_BGSAnimationSystemUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils()
{
    fBS2HkScaleSC_BGSAnimationSystemUtils = 1.0f / fHk2BSScaleSC_BGSAnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAnimationSystemUtils

// @f4 0x142ab3d10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils {
extern float DEG_15_BGSAnimationSystemUtils;
extern float fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils()
{
    fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils = DEG_15_BGSAnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAnimationSystemUtils

// @f4 0x142ab3d30
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils {
extern float DEG_15_BGSAnimationSystemUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils = DEG_15_BGSAnimationSystemUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSAnimationSystemUtils

// @f4 0x142ab3d50
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAnimationSystemUtils {
extern float DEG_1_BGSAnimationSystemUtils;
extern float fSmallAngleS_BGSAnimationSystemUtils;

void init_Movement_Constants_fSmallAngleS_BGSAnimationSystemUtils()
{
    fSmallAngleS_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAnimationSystemUtils

// @f4 0x142ab3d70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils {
extern float DEG_1_BGSAnimationSystemUtils;
extern float fSmallAngleSpeedS_BGSAnimationSystemUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils()
{
    fSmallAngleSpeedS_BGSAnimationSystemUtils = DEG_1_BGSAnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAnimationSystemUtils

// @f4 0x142ab3d90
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

// @f4 0x142ab3dc0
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
	uint64_t unk08;             // 08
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils

// @f4 0x142be7ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_2

// @f4 0x142be7eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_3

// @f4 0x142be7ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAnimationSystemUtils_4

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
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseContoursToControlSpeedS_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at bUseContoursToControlSpeedS_2)
void DestroyINISetting_bUseContoursToControlSpeeds_Animation()
{
	bUseContoursToControlSpeedS_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseContoursToControlSpeedS_2));
	Setting_dtor(&bUseContoursToControlSpeedS_2);
}
}   // namespace ns_atexit_bUseContoursToControlSpeedS

// @f4 0x142be7f50
namespace ns_atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char randomClipStartTimePercentageSC;
void BSFixedString_dtor(void *object);

void atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC() { BSFixedString_dtor(&randomClipStartTimePercentageSC); }
}   // namespace ns_atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC
