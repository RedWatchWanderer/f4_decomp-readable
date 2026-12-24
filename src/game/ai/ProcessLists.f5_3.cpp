// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new>

// @f4 0x140f058c0
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace ns_ProcessLists_DisableExcessDeadActors {
#define BSSIMPLELIST_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}

typedef BSSimpleList<Actor *> ActorNode;
struct ActorLink : ActorNode {
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    explicit ActorLink(Actor *p) : ActorNode(p) {}
};
// The node destructor detaches each successor before releasing it.
// @f4-second-body 0x140f186a0
void BSSimpleList_Actor_dtor(ActorNode *head) {
    while (head->m_pkNext) {
        ActorNode *next = head->m_pkNext->m_pkNext;
        head->m_pkNext->m_pkNext = 0;
        ActorNode *node = head->m_pkNext;
        if (node) {
            BSSimpleList_Actor_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head->m_pkNext = next;
    }
    head->m_item = 0;
}

class ActorList : public ActorNode {
  public:
    ActorList() : ActorNode(0) {}
    __forceinline void Clear() {
        while (m_pkNext) {
            ActorNode *node = m_pkNext;
            ActorNode *next = node->m_pkNext;
            node->m_pkNext = 0;
            BSSimpleList_Actor_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
            m_pkNext = next;
        }
        m_item = 0;
    }

    __forceinline void Append(Actor *p) {
        ActorNode *last = this;
        if (m_pkNext) {
            do {
                last = last->m_pkNext;
            } while (last->m_pkNext);
        }
        if (last->m_item) {
            last->m_pkNext = new ActorLink(p);
        } else
            last->m_item = p;
    }
};

class TESNPC {
  public:
    char header[0x70];
    unsigned actorFlags;
    char data[0x210 - 0x74];
    class BGSTerminal *pTerminal;
};
// The process level and fade state are both tested as full integers.
extern int Actor_GetProcessLevel(const Actor *);
extern int AIProcess_GetFadeState(const AIProcess *);
extern bool TESObjectREFR_GetQuestObject(const TESObjectREFR *);
extern bool TESObjectREFR_HasQuestObject(const TESObjectREFR *);
extern TESNPC *Actor_GetNPC(const Actor *);
extern bool ExtraDataList_HasExtra(const ExtraDataList *, unsigned char);
extern bool TESObjectREFR_GetEditorDead(const TESObjectREFR *);
extern float AIProcess_GetGreetingTimer(const AIProcess *);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
extern BSSimpleList<ReferenceHandle> *TESObjectREFR_GetEnableStateChildList(TESObjectREFR *);
extern void TESForm_SetInGameFormFlags(TESForm *, unsigned short, bool);
extern void AIProcess_FadeAndDisable(AIProcess *, Actor *);
extern unsigned Main_iSceneIsComplex, iRemoveExcessDeadCount_uValue_str, iRemoveExcessDeadTotalActorCount_uValue_str, iRemoveExcessDeadComplexCount_uValue_str, iRemoveExcessDeadComplexTotalActorCount_uValue_str;
extern const float real_7f7fffff;
extern float fRemoveExcessDeadTime_uValue_str, fRemoveExcessDeadComplexTime_uValue_str;
// The iterator survives the actor lookup in its own stack slot.
struct IteratorBase {
    ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
    T *current;
    ArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    ArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const ArrayIterator &it) const { return current != it.current; }
};
template <class T> class HandleArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    __forceinline ArrayIterator<T> begin() const {
        T *p = 0;
        if (size)
            p = static_cast<T *>(data);
        return p;
    }
    __forceinline ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};

class ProcessLists {
  public:
    char backgroundState[0x1c];
    float fRemoveExcessDeadTimer;
    char processSettings[0x40 - 0x20];
    HandleArray<ActorHandle> HighActorHandleArray;
    void DisableExcessDeadActors(float);
};
static inline bool HasFlag(unsigned flags, unsigned bit) { return (flags >> bit) & 1; }

static inline bool HasChildren(Actor *actor) {
    if (!TESObjectREFR_GetEnableStateChildList(actor))
        return false;
    BSSimpleList<ReferenceHandle> *children = TESObjectREFR_GetEnableStateChildList(actor);
    return !(children->m_pkNext == 0 && children->m_item.iBits == 0);
}

static inline void Disable(Actor *actor) {
    TESForm_SetInGameFormFlags(actor, 8, true);
    AIProcess_FadeAndDisable(actor->pCurrentProcess, actor);
}

static __forceinline void DisableSelectedActors(unsigned numDead, ActorList &deadActors, bool aggressive,
                                                unsigned maxDead) {
    if (aggressive) {
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item) && numDead >= maxDead;
             n = n->m_pkNext) {
            if (n->m_item) {
                Disable(n->m_item);
                --numDead;
            }
        }
    } else {
        Actor *oldest = 0;
        float minTimer = real_7f7fffff;
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item); n = n->m_pkNext) {
            Actor *actor = n->m_item;
            if (actor && (!oldest || AIProcess_GetGreetingTimer(actor->pCurrentProcess) < minTimer)) {
                oldest = actor;
                minTimer = AIProcess_GetGreetingTimer(actor->pCurrentProcess);
            }
        }
        if (oldest)
            Disable(oldest);
    }
}

// src: PC_PDB_2019 0x140f058c0
void ProcessLists::DisableExcessDeadActors(float afDeltaTime) {
    fRemoveExcessDeadTimer -= afDeltaTime;
    if (fRemoveExcessDeadTimer > 0)
        return;
    unsigned numDead = 0, numActors = 0;
    ActorList deadActors;

    for (auto hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spactor);
        Actor *actor = spactor;

        if (actor && !HasFlag(actor->iFormFlags, 21)) {
            ++numActors;
            if (actor->nLifeState == 2) {
                AIProcess *process = actor->pCurrentProcess;
                if (process && Actor_GetProcessLevel(actor) == 0 && AIProcess_GetFadeState(process) == 0 &&
                    !TESObjectREFR_GetQuestObject(actor) && !TESObjectREFR_HasQuestObject(actor) &&
                    !HasFlag(Actor_GetNPC(actor)->actorFlags, 5) &&
                    !ExtraDataList_HasExtra(actor->spExtraList.pPtr, 0x88) && !TESObjectREFR_GetEditorDead(actor) &&
                    AIProcess_GetGreetingTimer(process) < 0 && !Actor_GetNPC(actor)->pTerminal && !HasChildren(actor)) {
                    ++numDead;
                    deadActors.Append(actor);
                }
            }
        }
    }
    bool aggressive = Main_iSceneIsComplex != 0;
    if (numActors < 25)
        aggressive = false;
    fRemoveExcessDeadTimer = aggressive ? fRemoveExcessDeadComplexTime_uValue_str : fRemoveExcessDeadTime_uValue_str;
    unsigned maxDead = aggressive ? iRemoveExcessDeadComplexCount_uValue_str : iRemoveExcessDeadCount_uValue_str;
    unsigned maxActors = iRemoveExcessDeadTotalActorCount_uValue_str;
    if (aggressive)
        maxActors = iRemoveExcessDeadComplexTotalActorCount_uValue_str;
    // Both exits clear the chain before destroying the head.
    if (numDead < maxDead || numActors < maxActors) {
        deadActors.Clear();
        BSSimpleList_Actor_dtor(&deadActors);
        return;
    }
    DisableSelectedActors(numDead, deadActors, aggressive, maxDead);
    deadActors.Clear();
    BSSimpleList_Actor_dtor(&deadActors);
}
}   // namespace ns_ProcessLists_DisableExcessDeadActors
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
