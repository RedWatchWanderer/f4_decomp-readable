#include "NiMatrix3.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/BGSEquipIndex.h"
#include "shared/HandleManager.h"
#include "types/BGSEquipSlot.h"

class NiAVObject : public NiRefObject {};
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
class TBO_InstanceData;
class BGSObjectInstance {
public:
    TESBoundObject* pObject;
    TBO_InstanceData* spInstanceData;
};
struct EquippedItem {
    BGSObjectInstance Item;
    BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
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
extern Actor* pPlayer;
extern const NiPoint3 NiPoint3_ZERO;
extern bool TESObjectREFR_CanUnequipObject(const TESObjectREFR*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
class AIProcess { public: NiNode* GetWeaponBone(const Actor&, const BipedPtr&, BGSEquipIndex) throw(); };
extern void TESObjectREFR_SetItemOwnership(TESObjectREFR*, TESBoundObject*, unsigned, TESBoundObject*) throw();
struct HandleEntry { unsigned state; BSHandleRefObject* object; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& h, NiPointer<T>& out) throw() {
        if (h.iBits) {
            unsigned index = h.iBits & 0x1fffff;
            unsigned age = h.iBits & 0x3e00000;
            HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.assign(static_cast<T*>(e.object));
            if (!(e.state & 0x4000000) || (e.state & 0x3e00000) != age || (out.pObject->m_uiRefCount >> 11) != index)
                out.assign(0);
        } else out.assign(0);
        return out.pObject != 0;
    }
};
extern void TESObjectREFR_SetDroppedItemData(TESObjectREFR*, TESObjectREFR*) throw();
extern void AIProcess_ClearEquippedItem(AIProcess*, Actor*, TESBoundObject*, const BGSEquipSlot*) throw();
extern void TESObjectREFR_DropAddOn3DReplacement(TESObjectREFR*, NiAVObject*) throw();
struct lambda_1d36bcd47426e10ec8ea27afcb2c2c39 {
    Actor* __this;
    NiPointer<NiAVObject>& sp3d;
    const bool& bdying;
    int operator()(const EquippedItem& arEquippedItem) const;
};

// src: PC_PDB_2019 0x140dc7c10
int lambda_1d36bcd47426e10ec8ea27afcb2c2c39::operator()(const EquippedItem& arEquippedItem) const {
    if (TESObjectREFR_CanUnequipObject(__this, arEquippedItem.Item, arEquippedItem.pEquipSlot)) {
        BGSEquipIndex index = arEquippedItem.EquipIndex;
        NiNode* pnode = __this->pCurrentProcess->GetWeaponBone(*__this, ActorMethods::Get(__this).GetBiped(__this, false), index);
        const NiPoint3& position = pnode ? pnode->worldTranslate : __this->data.Location;
        NiPoint3 point;
        point.x = position.x; point.y = position.y; point.z = position.z;
        NiPoint3 rotate;
        if (pnode) {
            pnode->worldRotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
            sp3d.assign(pnode->GetChild(0));
        } else {
            rotate.x = NiPoint3_ZERO.x;
            rotate.y = NiPoint3_ZERO.y;
            rotate.z = NiPoint3_ZERO.z;
            sp3d.assign(0);
        }
        if (bdying)
            TESObjectREFR_SetItemOwnership(__this, arEquippedItem.Item.pObject, 0, pPlayer->data.pObjectReference);
        ObjectHandle handle;
        const ObjectHandle* droppedHandle = ActorMethods::Get(__this).DropItem(__this, &handle, arEquippedItem.Item, 0, 1, &point, &rotate);
        NiPointer<TESObjectREFR> spdropref = {0};
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(*droppedHandle, spdropref);
        TESObjectREFR* dropped = spdropref.pObject;
        TESObjectREFR_SetDroppedItemData(__this, dropped);
        AIProcess_ClearEquippedItem(__this->pCurrentProcess, __this, arEquippedItem.Item.pObject, arEquippedItem.pEquipSlot);
        if (dropped) {
            TESObjectREFR_DropAddOn3DReplacement(dropped, sp3d.pObject);
            dropped->BSHandleRefObject::DecRefCount();
        }
    }
    return 1;
}
