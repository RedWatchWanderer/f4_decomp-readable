// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x140eb1070
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateRefLight {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
// Partial views. The light transform and the two ownership roles are inferred.
class NiLight : public NiRefObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extra;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};
struct PlayerLight {
    NiLight* light;
    bool relativeToPlayer;
};
class EquippedItemInstance {
public:
    virtual ~EquippedItemInstance();
    long refCount;
};
struct EquipmentRefs {
    EquippedItemInstance* instance;
    const void* equipSlot;
    const void* equipData;
    NiRefObject* model;

    void Release() {
        NiRefObject* currentModel = model;
        if (currentModel) currentModel->DecRefCount();
        EquippedItemInstance* old = instance;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
};
struct EquippedItem { TESBoundObject* object; EquipmentRefs refs; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct TorchArray : BSScrapArrayAllocator, BSTArrayBase {
    void Initialize() {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    void Clear() {
        EquippedItem* item = static_cast<EquippedItem*>(data);
        if (item) {
            if (size) {
                uintptr_t refs = reinterpret_cast<uintptr_t>(&item->refs);
                size_t remaining = size;
                do {
                    reinterpret_cast<EquipmentRefs*>(refs)->Release();
                    refs += sizeof(EquippedItem); // Q14: iterate over the same subobject at the item stride.
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T>
struct LightIterator {
    T* cursor;
    LightIterator(T* p) : cursor(p) {}
    T*& unwrap() { return cursor; }
    LightIterator(const LightIterator& other) : cursor(other.cursor) {}
};

class PlayerCharacter;
struct CollectTorches {
    TorchArray& items;
};
struct UpdateTorch {
    PlayerCharacter* player;
    float& delta;
};
void AIProcess_ForEachEquippedItem_lambda_d835c3fd(AIProcess*, unsigned char, const CollectTorches&);
int lambda_a9a889ce_operator_call(const UpdateTorch*, const EquippedItem&);

class PlayerCharacter : public Actor {
public:
    virtual void UpdateRefLight(float afDelta);

    // src: PC_PDB_2019 PlayerCharacter::PlayerLights, not in the shared headers yet.
    BSTArray<PlayerLight,BSTArrayHeapAllocator>& GetPlayerLights() {
        return *reinterpret_cast<BSTArray<PlayerLight,BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0x7b0);
    }

    bool SkipLightTranslation() {
        typedef bool (*Query)(PlayerCharacter*);
        return (*reinterpret_cast<Query**>(this))[142](this);
    }
};

// src: PC_PDB_2019 0x140eb1070
void PlayerCharacter::UpdateRefLight(float afDelta) {
    TorchArray torchArray;
    torchArray.Initialize();
    CollectTorches collect = {torchArray};
    AIProcess_ForEachEquippedItem_lambda_d835c3fd(pCurrentProcess, 0x22, collect);
    UpdateTorch update = {this, afDelta};
    EquippedItem* first = static_cast<EquippedItem*>(torchArray.data);
    LightIterator<EquippedItem> it = torchArray.size == 0 ? nullptr : first;
    LightIterator<EquippedItem> end = torchArray.size == 0 ? nullptr : first + torchArray.size;
    // Q14: keep both advancing iterators by reference.
    EquippedItem*& itRef = it.unwrap();
    while (itRef != end.cursor) {
        if (lambda_a9a889ce_operator_call(&update, *itRef) != 1) break;
        ++itRef;
    }
    const NiPoint3 location = data.Location;
    if (!SkipLightTranslation()) {
        auto& lights = GetPlayerLights();
        LightIterator<PlayerLight> light = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data);
        LightIterator<PlayerLight> last = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data) + lights.size;
        for (PlayerLight*& entry = light.unwrap(); entry != last.cursor; ++entry) {
            if (entry->relativeToPlayer) {
                NiLight* ref = entry->light;
                ref->world.m_Translate = location + ref->world.m_Translate;
            }
        }
    }
    torchArray.Clear();
}
}   // namespace ns_PlayerCharacter_UpdateRefLight
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ece740
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    kAbort = 0,
    kContinue = 1
};
}

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

class EquippedNodeObject : public NiRefObject
{
public:
    void* pName;
    void* pExtraData;
    void* pControllers;
    void* pParent;
    float mWorldMatrix[12];
    float mWorldTranslate[3];
    float fWorldScale;
    float mLocalMatrix[12];
    NiPoint3 kTranslate;
};

struct EquippedSubData
{
    void* pWeaponModel;
    void* pAttachParent;
    void* pAnimGraph;
    void* pExtraState;
    EquippedNodeObject* pNodeObject;
};

struct EquippedItemData
{
    void* pVtable;
    uint32_t uiRefCount;
    uint32_t uiFlags;
    void* pAmmo;
    void* pOwner;
    void* pSoundHandle;
    EquippedSubData* pSubData;
};

struct EquippedItem
{
    TESForm* pForm;
    void* pInstanceData;
    void* pEquipSlot;
    void* pStackData;
    EquippedItemData* pData;
};

struct ShiftDeltaHolder
{
    const NiPoint3* pDelta;
};

struct ShiftInner
{
    const ShiftDeltaHolder* pHolder;
};

struct ShiftOuter
{
    const ShiftInner* pInner;
};

struct EquippedItemShiftVisitor
{
    const uint8_t* pTargetFormType;
    const ShiftOuter* pShiftOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pForm->cFormType == *pTargetFormType)
        {
            EquippedSubData* pSub = arItem.pData->pSubData;
            if (pSub)
            {
                const ShiftDeltaHolder* pHolder = pShiftOuter->pInner->pHolder;
                NiPointer<EquippedNodeObject> spNode(pSub->pNodeObject);
                if (spNode)
                {
                    spNode->kTranslate = spNode->kTranslate - *pHolder->pDelta;
                }
            }
        }
        return BSContainer::kContinue;
    }
};

class EquippedArrayView : public BSTArray<EquippedItem, BSTArrayHeapAllocator>
{
public:
    class const_iterator
    {
    public:
        const EquippedItem* pCurrent;
        const_iterator(const EquippedItem* p = 0) : pCurrent(p) {}
        const EquippedItem& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& r) const { return pCurrent != r.pCurrent; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data));
    }
    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data) + size);
    }

    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(const EquippedItemShiftVisitor& functor) const;
};

// src: PC_PDB_2019 0x140ece740
BSContainer::ForEachResult EquippedArrayView::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(const EquippedItemShiftVisitor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& rItem : *this)
    {
        eResult = functor(rItem);
        if (eResult == BSContainer::kAbort)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
