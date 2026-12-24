// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "NiRefObject.h"

// @f4 0x140e76f60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_ComputeShouldUseTorch {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
enum MyWS { MWS_0 = 0, MWS_1 = 1, MWS_2 = 2, MWS_3 = 3 };
static __forceinline MyWS GetWS(const Actor* a) { return static_cast<MyWS>(a->nWeaponState); }

class BGSEquipSlot;
class NiNode;
struct BGSEquipTypeAccess {
    struct Methods {
        void* baseSlots[7];
        const BGSEquipSlot* (*GetEquipSlot)(const BGSEquipTypeAccess*, const void*);
    };
    const Methods* methods;
};
class TESObjectLIGH : public TESForm {
public:
    char boundObjectData[0xe0];
    BGSEquipTypeAccess equipType;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long count;

};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->count) == 0)
            delete data;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance item;
    char slotData[16];
    NiRefObject* equippedData;
    ~EquippedItem() {
        NiRefObject* data = equippedData;
        if (data)
            data->DecRefCount();
    }
};
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

template<class T> class ItemIterator {
public:
    explicit ItemIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    ItemIterator& operator++() { ++current; return *this; }
    bool operator!=(const ItemIterator& other) const { return current != other.current; }
private:
    T* current;
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() { Clear(); }
    void Clear() {
        T* element = static_cast<T*>(this->data);
        if (element) {
            DestroyElements(element, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
    static __forceinline void DestroyElements(T* element, unsigned int count) {
        for (unsigned int i = 0; i < count; ++i)
            element[i].~T();
    }
    ItemIterator<T> begin() { return ItemIterator<T>(!this->size ? 0 : static_cast<T*>(this->data)); }
    ItemIterator<T> end() { return ItemIterator<T>(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    template<class F> BSContainer::ForEachResult ForEach(F& visit) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        T* pCur = !this->size ? 0 : static_cast<T*>(this->data);
        T* pSpill;
        T** apSpill[1] = { &pSpill };
        *apSpill[0] = pCur;
        T* pEnd = !this->size ? 0 : static_cast<T*>(this->data) + this->size;
        for (; pCur != pEnd; ++pCur, *apSpill[0] = pCur) {
            result = visit(*pCur);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};
class ActorEquipManager {
public:
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, const BGSEquipSlot*, bool, bool, bool, bool, bool);
    void UnequipItems(Actor*, const BSScrapArray<EquippedItem>&, bool);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;
extern Actor* pPlayer_2;
extern bool bAllowShadowcasterNPCLights_uValue_str;
extern float appTimer_fDelta;

struct MiddleHighProcessData {
    char pad0[0x3c0];
    void* torchBlocker;
    char pad3c8[0x7c];
    float torchTimer;
};
class AIProcess {
public:
    void ComputeShouldUseTorch(Actor* apActor);
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot*) const;
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

bool Actor_IsInSittingSleepingState(Actor*, bool);
bool Actor_IsSneaking(const Actor*);
bool Actor_IsFollowing_Actor(Actor*, Actor*);
bool Actor_IsOnMount(const Actor*);
bool Actor_CalculateDarkEnoughForTorch(Actor*);
bool ActorState_DoGetMoveModeBits(const ActorState*, unsigned short);
TESObjectLIGH* TESObjectREFR_GetBestLight(const TESObjectREFR*);
void TESObjectREFR_ShowDefaultOffAddonLights(NiNode*, bool, bool);
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }

struct TorchCollector { BSScrapArray<EquippedItem>& items; };
void AIProcess_ForEachEquippedItem_lambda_18ba0da5(AIProcess*, unsigned char, const TorchCollector&);
class lambda_e232aac21399607187c788e62a77e6da {
public:
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
struct UnequipTorch {
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
BSContainer::ForEachResult lambda_026f3c46_operator_call(const UnequipTorch*, const EquippedItem&);
inline BSContainer::ForEachResult UnequipTorch::operator()(const EquippedItem& item) const {
    return lambda_026f3c46_operator_call(this, item);
}

struct SceneObjectAccess {
    struct Methods {
        void* baseSlots[4];
        NiNode* (*AsNode)(SceneObjectAccess*);
    };
    Methods* methods;
    NiNode* AsNode() { return methods->AsNode(this); }
};
struct ActorSceneAccess {
    struct Methods {
        void* prefix[140];
        SceneObjectAccess* (*Get3D)(const Actor*);
        void* actorSlots[113];
        bool (*CheckTorchState)(Actor*);
    };
    Methods* methods;
};
inline SceneObjectAccess* GetActor3D(const Actor* actor) {
    return reinterpret_cast<const ActorSceneAccess*>(actor)->methods->Get3D(actor);
}
// src: PC_PDB_2019 0x140e76f60
void AIProcess::ComputeShouldUseTorch(Actor* apActor) {
    if (!pMiddleHigh)
        return;

    if (!Actor_IsInSittingSleepingState(apActor, false) && !(pMiddleHigh && pMiddleHigh->torchBlocker) &&
        (!Actor_IsSneaking(pPlayer_2) || !Actor_IsFollowing_Actor(apActor, pPlayer_2))) {
        if (reinterpret_cast<ActorSceneAccess*>(apActor)->methods->CheckTorchState(apActor) ||
            Actor_IsInSittingSleepingState(apActor, false))
            return;

        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        AIProcess_ForEachEquippedItem_lambda_18ba0da5(this, 0x22, collect);
        lambda_e232aac21399607187c788e62a77e6da visitor = {apActor};
        if (torchArray.ForEach(visitor) == BSContainer::Stop)
            return;
        if (pMiddleHigh && !(pMiddleHigh->torchTimer >= 0.0f)) {

            bool useTorch = Actor_CalculateDarkEnoughForTorch(apActor);
            TESObjectLIGH* light = 0;
            if (useTorch && !torchArray.size && GetWS(apActor) >= MWS_3) {
                light = TESObjectREFR_GetBestLight(apActor);
                if (light && GetEquippedItem(light->equipType.methods->GetEquipSlot(&light->equipType, 0)).object)
                    useTorch = false;
            }
            if (useTorch) {
                if (!torchArray.size) {
                    if (!light)
                        light = TESObjectREFR_GetBestLight(apActor);
                    if (light)
                        { BGSObjectInstance inst(light, 0); BSTSingletonSDMBase_pinstanceS_71->EquipObject(apActor, inst, 0, 1, 0, true, false, true, false, false); }
                }
                TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, true, !bAllowShadowcasterNPCLights_uValue_str);
            } else {
                if (torchArray.size)
                    BSTSingletonSDMBase_pinstanceS_71->UnequipItems(apActor, torchArray, false);
                TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
            }
        } else if (pMiddleHigh) {
            pMiddleHigh->torchTimer -= appTimer_fDelta;
        }
    } else {
        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        AIProcess_ForEachEquippedItem_lambda_18ba0da5(this, 0x22, collect);
        UnequipTorch visitor = {apActor};
        torchArray.ForEach(visitor);

        Actor* player = pPlayer_2;
        if (player->nStance == 1 &&
            (!ActorState_DoGetMoveModeBits(player, 0x400) || PowerArmor::QActorInPowerArmor(*player)) &&
            !Actor_IsOnMount(player) && Actor_IsFollowing_Actor(apActor, pPlayer_2))
            TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
    }
}
}   // namespace ns_AIProcess_ComputeShouldUseTorch
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
