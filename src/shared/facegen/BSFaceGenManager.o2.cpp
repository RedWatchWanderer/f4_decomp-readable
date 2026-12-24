// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140678b20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenManager_PreLoadPresetsTextures {
#define BSTARRAY_SPECIAL_MEMBERS

class TESNPC;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
    T *ptr;
};
namespace BSFaceGenUtils { class FaceGenData; }
typedef BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount> FaceDataPtr;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T *current;
        iterator(T *entry) : current(entry) {}
        T &operator*() const { return *current; }
        iterator &operator++() { ++current; return *this; }
        bool operator!=(const iterator &rhs) const { return current != rhs.current; }
    };
    iterator begin() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p;
    }
    iterator end() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p + n;
    }
    BSTArray() { size = 0; }
    ~BSTArray() { Clear(); }
    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Push(const T &value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1)) {
            T *slot = static_cast<T *>(this->data) + index;
            if (slot) new (slot) T(value);
        }
    }
};
typedef BSTArray<TESNPC *,BSTArrayHeapAllocator> NPCArray;
namespace BGSCharacterTint {
class Entry { public: virtual ~Entry(); };
namespace Template {class Groups;}
class Entries : public BSTArray<Entry *,BSTArrayHeapAllocator> {
public:
    __forceinline ~Entries() {
        for (Entry *entry : *this) delete entry;
        Clear();
    }
    void MakeContiguous(const Template::Groups *);
};
}
class TESNPC {
public:
    char actorBaseData[0x300];
    BGSCharacterTint::Entries *pTintingData;
    const BGSCharacterTint::Template::Groups *GetTintingTemplate() const;
};
class Actor {
public:
    TESNPC *GetNPC() const;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xd00];
    BGSCharacterTint::Entries *pTintingData;
};
class BSFaceGenPendingHeadData {
public:
    char headData[0x83];
    bool bCustomizationPending;
};
class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        void *spGeom;
        BSFaceGenPendingHeadData *spPendingHeadData;
        void (*pOnFinish)(void *);
        void *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        FaceDataPtr spFaceGenData;
    };
    char pendingQueues[0x31b8];
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    BSSpinLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    char OwnCustomizationData[0x238];
    TESNPC *pCachedNPC;
    FaceDataPtr spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot;
    enum PendingTextureState { Loading = 3 } ePendingState;

    void PreLoadPresetsTextures(const FaceDataPtr &, TESNPC *, const NPCArray *, unsigned) throw(); // Q14: nonthrowing preload
};
extern bool BSTArray_AppendTo_BSTArray_TESNPC_BSTArrayHeapAllocator(const NPCArray *, NPCArray &);
extern bool BSFaceGenUtils_PollFaceCustomizationLoads(const BSFaceGenUtils::FaceGenData &);
extern void BGSCharacterTint_Entries_CopyFrom(BGSCharacterTint::Entries *, const BGSCharacterTint::Entries *);
extern bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(TESNPC &, const BGSCharacterTint::Entries &, BSFaceGenUtils::FaceGenData &, void *, unsigned, bool);
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
// src: PC_PDB_2019 0x140678b20
void BSFaceGenManager::PreLoadPresetsTextures(const FaceDataPtr &aspFaceGenData, TESNPC *apNPC,
    const NPCArray *pCharacterPresetsA, unsigned uiPivotIndex) throw() {
    MemoryContext context(78);
    if (CurrentPendingCustomization.spPendingHeadData)
        CurrentPendingCustomization.spPendingHeadData->bCustomizationPending = false;
    if (CurrentPendingCustomization.pOnFinish)
        CurrentPendingCustomization.pOnFinish(CurrentPendingCustomization.pOnFinishData);
    pCachedNPC = apNPC;
    spCachedFaceGenData = aspFaceGenData;
    if (pCharacterPresetsA)
        BSTArray_AppendTo_BSTArray_TESNPC_BSTArrayHeapAllocator(pCharacterPresetsA, CachedNPCsA);
    else
        CachedNPCsA.Push(apNPC);
    uiPresetPreloadingPivot = uiPivotIndex < CachedNPCsA.size ? uiPivotIndex : 0;
    if (!BSFaceGenUtils_PollFaceCustomizationLoads(*spCachedFaceGenData.ptr)) ePendingState = Loading;
    if (ePendingState != Loading) {
        TESNPC *preset = static_cast<TESNPC **>(CachedNPCsA.data)[uiPresetPreloadingPivot];
        BGSCharacterTint::Entries tintingArray;
        const BGSCharacterTint::Entries *tints = preset == pPlayer_2->GetNPC() ?
            pPlayer_2->pTintingData : preset->pTintingData;
        if (tints) BGSCharacterTint_Entries_CopyFrom(&tintingArray, tints);
        tintingArray.MakeContiguous(preset->GetTintingTemplate());
        BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(*preset, tintingArray, *spCachedFaceGenData.ptr, pCustomizationBuffer, 0, true);
        uiCurrentPresetPreloading = uiPresetPreloadingPivot;
        ePendingState = Loading;
    } else {
        uiCurrentPresetPreloading = static_cast<unsigned>(-2);
    }
}
}   // namespace ns_BSFaceGenManager_PreLoadPresetsTextures
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
