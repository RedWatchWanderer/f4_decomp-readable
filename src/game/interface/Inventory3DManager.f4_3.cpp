// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include <xmmintrin.h>

// @f4 0x141289f80
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const NiPoint2 NiPoint2_ZERO;
extern const unsigned BSTScatterTableKernel_deadbeef_107;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void BSTScatterTableBase_Rehash_Inventory3DManager(void *self);

class Inventory3DManager;
class BSInputEventUser {
  public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
    BSInputEventUser() : InputEventHandlingEnabled(true) {}
};
struct LoadedInventoryModel;
struct LoadedModels : BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> {
    explicit LoadedModels(unsigned count) {
        InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), count, 0xa0);
    }
};

struct ManagerEntry {
    Inventory3DManager *key;
    ManagerEntry *next;
};
struct ManagerTable {
    unsigned allocator;
    unsigned capacity;
    unsigned freeCount;
    unsigned freeIndex;
    ManagerEntry *sentinel;
    void *storage;
    ManagerEntry *entries;

    static inline unsigned Hash(Inventory3DManager *key) {
        unsigned crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<uintptr_t>(key), 0);
        return crc;
    }
    __forceinline void Insert(Inventory3DManager *manager) {
        const unsigned hash = Hash(manager);
        for (;;) {
            ManagerEntry *slots = entries;
            if (slots) {
                unsigned mask = capacity - 1;
                ManagerEntry *bucket = slots + (hash & mask);
                if (!bucket->next) {
                    ManagerEntry *end = sentinel;
                    bucket->key = manager;
                    bucket->next = end;
                    --freeCount;
                    return;
                }
                ManagerEntry *p = bucket;
                do {
                    if (p->key == manager)
                        return;
                    p = p->next;
                } while (p != sentinel);
                if (freeCount) {
                    ManagerEntry *available = 0;
                    while (!available) {
                        freeIndex = (freeIndex - 1) & mask;
                        ManagerEntry *candidate = slots + freeIndex;
                        if (!candidate->next)
                            available = candidate;
                    }
                    --freeCount;
                    unsigned residentHash = Hash(bucket->key);
                    ManagerEntry *home = slots + (size_t(residentHash) & (capacity - 1));
                    if (bucket == home) {
                        ManagerEntry *next = bucket->next;
                        available->key = manager;
                        available->next = next;
                        bucket->next = available;
                    } else {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(available, sizeof(*available), bucket, sizeof(*bucket));
                        home->next = available;
                        bucket->next = sentinel;
                        bucket->key = manager;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_Inventory3DManager(this);
        }
    }
};
extern ManagerTable nsInventory3DManager_Active3DManagers_at_8;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class BGSInventoryItem {
  public:
    class Stack;
    TESBoundObject *pObject;
    Stack *spStackData;
    BGSInventoryItem() : pObject(0), spStackData(0) {}
};
struct RendererUserSet {
    void *policy;
    unsigned allocator;
    unsigned capacity, freeCount, freeIndex;
    const unsigned *sentinel;
    void *storage;
    void *entries;
    RendererUserSet()
        : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_107), entries(0) {}
};
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask;
}
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    T *m_pObject;
};
class NiQuaternion {
  public:
    float w, x, y, z;
};

struct ModelRotation : NiMatrix3 {
    explicit ModelRotation(const NiMatrix3 &rotation) {
        _mm_store_ps(m_pEntry[0].m_pt, _mm_load_ps(rotation.m_pEntry[0].m_pt));
        _mm_store_ps(m_pEntry[1].m_pt, _mm_load_ps(rotation.m_pEntry[1].m_pt));
        _mm_store_ps(m_pEntry[2].m_pt, _mm_load_ps(rotation.m_pEntry[2].m_pt));
    }
};
struct OriginalExtra : BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> {
    OriginalExtra() { pPtr = 0; }
};
class Inventory3DManager : public BSInputEventUser {
  public:
    Inventory3DManager();
    virtual ~Inventory3DManager();
    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) LoadedModels LoadedModelsA;
    NiPoint3 InitialPosition, StoredPostion;
    ModelRotation InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR *pTempRef;
    OriginalExtra spOriginalExtra;
    BSFixedString str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    unsigned uiItemExtraIndex;
    TESForm *pItemBase;
    unsigned char DisableInputUserCount;
    RendererUserSet DisableRendererUsers;
    float fStoredXRotation, fZoomDirection, fZoomProgress;
    float MinZoomModifier, MaxZoomModifier;
    unsigned uiHightlightedPart;
    bool bQueueShowItem, bMouseRotation, bPrevUsesCursorFlag, bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// src: PC_PDB_2019 0x141289f80
Inventory3DManager::Inventory3DManager()
    : bUseBoundForScale(false), bStartedZoomThisFrame(false), bUseStoredModelPosition(false),
      bRotating(false), bModelPositionInScreenCoords(false), ModelPosition(NiPoint3::ZERO),
      ModelScale(1.0f), LoadedModelsA(7), InitialPosition(NiPoint3::ZERO),
      StoredPostion(NiPoint3::ZERO), InitialRotation(NiMatrix3_IDENTITY), PreviousInput(NiPoint2_ZERO),
      spLoadTask(), pTempRef(0), spOriginalExtra(), uiItemExtraIndex(0), pItemBase(0),
      DisableInputUserCount(0), fStoredXRotation(0), fZoomDirection(0), fZoomProgress(0),
      uiHightlightedPart(0), bQueueShowItem(false), bMouseRotation(false),
      AddedLightsToScene(false) {
    nsInventory3DManager_Active3DManagers_at_8.Insert(this);
}
}   // namespace ns_Inventory3DManager_ctor
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
