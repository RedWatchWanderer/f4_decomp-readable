#include "Actor.h"
#include "BSPointerHandle.h"

class NiAVObject : public NiRefObject {};
class NiMatrix3 {
public:
    float entry[3][4];
    bool ToEulerAnglesXYZ(float&, float&, float&) const throw();
};
template<class T> class NiPointer {
public:
    T* pObject;
    void assign(T* next) {
        if (pObject != next) {
            T* previous = pObject;
            if (next) next->IncRefCount();
            pObject = next;
            if (previous) previous->DecRefCount();
        }
    }
};
class NiNode : public NiAVObject {
public:
    char transformState[0x60];
    NiMatrix3 worldRotate;
    NiPoint3 worldTranslate;
    char nodeState[0x128 - 0xac];
    NiPointer<NiAVObject>* children;
    unsigned short capacity, freeIndex;
    NiAVObject* GetChild(unsigned i) const { if (freeIndex <= i) return 0; return children[i].pObject; }
};
class BGSObjectInstance {
public:
    TESBoundObject* object;
    void* instanceData;
};
class BGSEquipSlot;
class BGSEquipIndex { public: unsigned int index; };
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
};
typedef BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> BipedPtr;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ObjectHandle;
struct ActorMethods {
    void* beforeBiped[161];
    const BipedPtr& (*GetBiped)(Actor*, bool);
    void* beforeDrop[73];
    ObjectHandle* (*DropItem)(Actor*, ObjectHandle*, const BGSObjectInstance&, void*, unsigned, const NiPoint3*, const NiPoint3*);
    static const ActorMethods& Get(Actor* actor) { return **reinterpret_cast<const ActorMethods* const*>(actor); }
};
extern Actor* pPlayer_2;
extern const NiPoint3 NiPoint3_ZERO_2;
extern bool TESObjectREFR_CanUnequipObject(const TESObjectREFR*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
class AIProcess { public: NiNode* GetWeaponBone(const Actor&, const BipedPtr&, BGSEquipIndex) throw(); };
extern void TESObjectREFR_SetItemOwnership(TESObjectREFR*, TESBoundObject*, unsigned, TESBoundObject*) throw();
class HandleManager;
struct HandleEntry { unsigned state; BSHandleRefObject* object; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& h, NiPointer<T>& out) throw() {
        if (h.iBits) {
            unsigned index = h.iBits & 0x1fffff;
            HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.assign(static_cast<T*>(e.object));
            if (!(e.state & 0x4000000) || ((e.state ^ h.iBits) & 0x3e00000) || (out.pObject->m_uiRefCount >> 11) != index)
                out.assign(0);
        } else out.assign(0);
        return out.pObject != 0;
    }
};
extern void TESObjectREFR_SetDroppedItemData(TESObjectREFR*, TESObjectREFR*) throw();
extern void AIProcess_ClearEquippedItem(AIProcess*, Actor*, TESBoundObject*, const BGSEquipSlot*) throw();
extern void TESObjectREFR_DropAddOn3DReplacement(TESObjectREFR*, NiAVObject*) throw();
struct lambda_1d36bcd47426e10ec8ea27afcb2c2c39 {
    Actor* actor;
    NiPointer<NiAVObject>& replacement;
    const bool& setOwnership;
    int operator()(const EquippedItem& arEquippedItem) const;
};

// src: PC_PDB_2019 0x140dc7c10
int lambda_1d36bcd47426e10ec8ea27afcb2c2c39::operator()(const EquippedItem& arEquippedItem) const {
    if (TESObjectREFR_CanUnequipObject(actor, arEquippedItem.item, arEquippedItem.equipSlot)) {
        BGSEquipIndex index = arEquippedItem.equipIndex;
        NiNode* bone = actor->pCurrentProcess->GetWeaponBone(*actor, ActorMethods::Get(actor).GetBiped(actor, false), index);
        const NiPoint3& position = bone ? bone->worldTranslate : static_cast<const NiPoint3&>(actor->data.Location);
        NiPoint3 point;
        point.x = position.x; point.y = position.y; point.z = position.z;
        NiPoint3 rotate;
        if (bone) {
            bone->worldRotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
            replacement.assign(bone->GetChild(0));
        } else {
            rotate.x = NiPoint3_ZERO_2.x;
            rotate.y = NiPoint3_ZERO_2.y;
            rotate.z = NiPoint3_ZERO_2.z;
            replacement.assign(0);
        }
        if (setOwnership)
            TESObjectREFR_SetItemOwnership(actor, arEquippedItem.item.object, 0, pPlayer_2->data.pObjectReference);
        ObjectHandle handle;
        const ObjectHandle* droppedHandle = ActorMethods::Get(actor).DropItem(actor, &handle, arEquippedItem.item, 0, 1, &point, &rotate);
        NiPointer<TESObjectREFR> spdropref = {0};
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(*droppedHandle, spdropref);
        TESObjectREFR* dropped = spdropref.pObject;
        TESObjectREFR_SetDroppedItemData(actor, dropped);
        AIProcess_ClearEquippedItem(actor->pCurrentProcess, actor, arEquippedItem.item.object, arEquippedItem.equipSlot);
        if (dropped) {
            TESObjectREFR_DropAddOn3DReplacement(dropped, replacement.pObject);
            dropped->BSHandleRefObject::DecRefCount();
        }
    }
    return 1;
}
