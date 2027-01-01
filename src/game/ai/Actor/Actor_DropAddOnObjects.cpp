#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "types/BGSEquipSlot.h"

class Actor;
class AIProcess;
class BipedAnim;
class BSFadeNode;
class TESObjectCELL;
struct ActorVTable;

struct NiMatrix3
{
    float entries[3][3];
    bool ToEulerAnglesXYZ(float& x, float& y, float& z) const;
};

struct NiTransform
{
    NiMatrix3 rotation;
    char alignment[12];
    NiPoint3 translation;
    float translationPad;
    float scale;
    char alignmentEnd[12];
};

class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* AsNiNode();
    virtual void* AsSwitchNode();
    virtual void* AsGeometry();
    virtual BSFadeNode* AsBSFadeNode();

    char sceneData[0x60];
    NiTransform world;
    char boundsData[0x48];
    uint64_t m_uFlags;
};

template <class T>
struct NiPointer
{
    T* object;

    NiPointer(T* object = nullptr) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    void operator=(T* replacement)
    {
        if (object != replacement)
        {
            T* old = object;
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (old)
                old->DecRefCount();
        }
    }
};

class NiNode : public NiAVObject
{
public:
    char nodeData[0x18];
    struct
    {
        NiPointer<NiAVObject>* data;
        unsigned short growBy;
        unsigned short size;
    } children;

    NiAVObject* GetChildAt(unsigned short index) const
    {
        if (children.size <= index)
            return nullptr;
        return children.data[index].object;
    }
};


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int uiRefCount;
};

struct InstanceDataPtr
{
    TBO_InstanceData* pPtr;

    ~InstanceDataPtr()
    {
        TBO_InstanceData* instance = pPtr;
        if (instance && _InterlockedDecrement(reinterpret_cast<long*>(&instance->uiRefCount)) == 0)
            delete instance;
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    InstanceDataPtr instanceData;

    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& other);
};

struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    NiPointer<NiRefObject> data;
};

template <class T>
struct BSTArrayConstIterator
{
    const T* current;

    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other.current) {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++()
    {
        BSTArrayConstIterator<T>::operator++();
        return *this;
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = static_cast<T*>(data);
        if (size == 0)
            first = nullptr;
        return BSTArrayIterator<T>(first);
    }

    const T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(data) + size;
    }

    template <class Visitor, int (*Visit)(const Visitor*, const T&)>
    void ForEach(const Visitor& visitor)
    {
        BSTArrayIterator<T> item = begin();
        const T* last = end();
        if (item.current != last)
        {
            do
            {
                if (Visit(&visitor, *item) != 1)
                    break;
            } while ((++item).current != last);
        }
    }

    ~BSScrapArray()
    {
        T* item = static_cast<T*>(data);
        if (item)
        {
            DestructItems(item, 0, size);
            Deallocate();
            size = 0;
        }
    }

private:
    static __forceinline void DestructItems(T* items, uint32_t first, uint32_t count)
    {
        if (count)
        {
            // Q14: Walk the slot records by their instance-data member during destruction.
            const size_t instanceOffset = offsetof(T, item) + offsetof(BGSObjectInstance, instanceData);
            unsigned char* cursor = reinterpret_cast<unsigned char*>(&items[first].item.instanceData);
            size_t remaining = count;
            do
            {
                T* item = reinterpret_cast<T*>(cursor - instanceOffset);
                item->data.~NiPointer();
                reinterpret_cast<InstanceDataPtr*>(cursor)->~InstanceDataPtr();
                cursor += sizeof(T);
            } while (--remaining);
        }
    }
};

struct EquippedWeapon : EquippedItem {};

struct BSPointerHandle
{
    unsigned int iBits;
};

enum BIPED_OBJECT { BO_NONE = -1 };

class TESObjectREFR
{
public:
    BSHandleRefObject& HandleRefObject() { return handleRefObject; }
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT slot, ENUM_FORM_ID formType) const;

    ActorVTable* vtable;
    char formData[0x18];
    BSHandleRefObject handleRefObject;
    char referenceData[0x90];
    NiPoint3 angle;
    float anglePad;
    NiPoint3 location;
    float locationPad;
    TESForm* data_pObjectReference;
};

struct ObjectRefPtr
{
    TESObjectREFR* object;
    explicit ObjectRefPtr(TESObjectREFR* object) : object(object) {}
    ~ObjectRefPtr()
    {
        if (object)
            object->HandleRefObject().DecRefCount();
    }
};

template <class T>
struct CollectEquipped
{
    BSScrapArray<T>* array;
};

struct CollectEquippedWeapon
{
    const CollectEquipped<EquippedWeapon>* arFunctor;
};

struct DropEquipped
{
    Actor* actor;
    NiPointer<NiAVObject>* model;
    bool* dying;
};

struct ActorVTable
{
    char formVirtuals[0x460];
    NiAVObject* (*Get3D)(Actor*);
    char referenceVirtuals[0xa0];
    const BipedAnim* (*GetBiped)(Actor*, bool);
    char actorVirtuals[0xf0];
    bool (*IsDead)(Actor*, bool);
    char inventoryVirtuals[0x150];
    const BSPointerHandle* (*DropObject)(Actor*, BSPointerHandle*, const BGSObjectInstance*,
        TESObjectCELL*, int, const NiPoint3*, const NiPoint3*);
};

class Actor : public TESObjectREFR
{
public:
    char stateBase[0x48];
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned stateFlags : 11;
    char actorData[0x1cc];
    AIProcess* pCurrentProcess;

    void DropAddOnObjects();
};

extern "C" {
extern TESObjectREFR* pPlayer_2;
extern NiPoint3 NiPoint3_ZERO;

BIPED_OBJECT TESObjectREFR_GetShieldObject(Actor*);
const BGSEquipSlot* BGSEquipType_GetEquipSlot_BGSObjectInstance(const BGSObjectInstance*);
bool TESObjectREFR_CanUnequipObject(Actor*, const BGSObjectInstance*, const BGSEquipSlot*);
void TESObjectREFR_SetItemOwnership(Actor*, TESForm*, TESObjectCELL*, TESForm*);
NiNode* AIProcess_GetShieldBone(AIProcess*, const BipedAnim*);
void NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3*, float*, float*, float*);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle*, TESObjectREFR**);
void TESObjectREFR_SetDroppedItemData(Actor*, TESObjectREFR*);
void TESObjectREFR_DropAddOn3DReplacement(TESObjectREFR*, NiAVObject*);
void AIProcess_ForEachEquippedItem_lambda_5a7c05b1(AIProcess*, unsigned char, const CollectEquipped<EquippedItem>*);
void AIProcess_ForEachEquippedItem_lambda_8c842921(AIProcess*, unsigned char, const CollectEquippedWeapon*);
int Actor_lambda_1d36bcd4_operator_call(const DropEquipped*, const EquippedItem&);
int Actor_lambda_419dc0a2_operator_call(const DropEquipped*, const EquippedWeapon&);
void BSFadeNode_UpdateGeomArray(BSFadeNode*, unsigned int);
}

// src: PC_PDB_2019 0x140d78810
void Actor::DropAddOnObjects()
{
    if (pCurrentProcess)
    {
        bool bdying = lifeState == 1 || vtable->IsDead(this, true);
        NiPointer<NiAVObject> sp3d;
        const BIPED_OBJECT eshield = TESObjectREFR_GetShieldObject(this);
        BGSObjectInstance addonObj(nullptr, nullptr);
        if (eshield != BO_NONE)
        {
            addonObj = GetEquippedObject(eshield, NO_FORM);
            if (addonObj.pObject && TESObjectREFR_CanUnequipObject(this, &addonObj, BGSEquipType_GetEquipSlot_BGSObjectInstance(&addonObj))
                && addonObj.pObject && (addonObj.pObject->cFormType != 0x1d
                    || addonObj.pObject->GetPlayable(addonObj.instanceData.pPtr)))
            {
                const BipedAnim* biped = vtable->GetBiped(this, false);
                NiNode* pnode = AIProcess_GetShieldBone(pCurrentProcess, biped);
                const NiPoint3& origin = pnode ? pnode->world.translation : location;
                NiPoint3 point;
                point.x = origin.x;
                point.y = origin.y;
                point.z = origin.z;
                NiPoint3 rotate;
                if (pnode)
                {
                    NiMatrix3_ToEulerAnglesXYZ(&pnode->world.rotation, &rotate.x, &rotate.y, &rotate.z);
                    sp3d = pnode->GetChildAt(0);
                }
                else
                {
                    rotate.x = NiPoint3_ZERO.x;
                    rotate.y = NiPoint3_ZERO.y;
                    rotate.z = NiPoint3_ZERO.z;
                }

                if (bdying)
                    TESObjectREFR_SetItemOwnership(this, addonObj.pObject, nullptr, pPlayer_2->data_pObjectReference);

                BSPointerHandle droppedHandle;
                const BSPointerHandle* handle =
                    vtable->DropObject(this, &droppedHandle, &addonObj, nullptr, 1, &point, &rotate);
                TESObjectREFR* spdropref = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &spdropref);
                ObjectRefPtr dropped(spdropref);
                TESObjectREFR_SetDroppedItemData(this, dropped.object);
                if (dropped.object)
                    TESObjectREFR_DropAddOn3DReplacement(dropped.object, sp3d.object);
            }
        }

        BSScrapArray<EquippedItem> torchArray;
        {
            const CollectEquipped<EquippedItem> collect = { &torchArray };
            AIProcess_ForEachEquippedItem_lambda_5a7c05b1(pCurrentProcess, 0x22, &collect);
        }
        const DropEquipped dropTorch = { this, &sp3d, &bdying };
        torchArray.ForEach<DropEquipped, Actor_lambda_1d36bcd4_operator_call>(dropTorch);

        BSScrapArray<EquippedWeapon> weaponArray;
        {
            const CollectEquipped<EquippedWeapon> collect = { &weaponArray };
            const CollectEquippedWeapon collectWeapon = { &collect };
            AIProcess_ForEachEquippedItem_lambda_8c842921(pCurrentProcess, 0x2b, &collectWeapon);
        }
        const DropEquipped dropWeapon = { this, &sp3d, &bdying };
        weaponArray.ForEach<DropEquipped, Actor_lambda_419dc0a2_operator_call>(dropWeapon);

        NiPointer<NiAVObject> scene(vtable->Get3D(this));
        if (scene.object)
        {
            scene.object->m_uFlags &= ~(1ull << 30);
            const uint64_t lowFlags = static_cast<int32_t>(scene.object->m_uFlags);
            if (static_cast<unsigned char>(lowFlags >> 14) & 1)
            {
                BSFadeNode* pfadeNode = scene.object->AsBSFadeNode();
                if (pfadeNode)
                    BSFadeNode_UpdateGeomArray(pfadeNode, ~0u);
            }
        }
    }
}
