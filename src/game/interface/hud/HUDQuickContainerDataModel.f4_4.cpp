// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a92350
namespace ns_HUDQuickContainerDataModel_OnActivate {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class TESBoundObject {};
class TESFurniture : public TESBoundObject {
public:
    enum WorkbenchType : unsigned char { kPowerArmor = 8 };
    bool IsWorkbench(const class TESObjectREFR* reference) const;

    unsigned char furnitureData[0x178];
    WorkbenchType workbenchType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    int GetInventoryCount(bool includeEquipped, bool includeQuestObjects) const;
    bool IsFurniture() const;
    bool IsActivationBlocked() const;
    void DisableInputForPlayer(const char* origin, unsigned int flags);

    TESBoundObject* GetObjectReference() const { return baseObject; }
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

template <class T>
struct NiPointer {
    ~NiPointer() {
        if (ptr)
            ptr->DecRef();
    }

    operator bool() const { return ptr != nullptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* get() const { return ptr; }

    T* ptr;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& reference);
extern PlayerCharacter* pPlayer_2;

class BGSSoundDescriptorForm;
struct Cached140c8e910;
Cached140c8e910* GetCached140c8e910();
namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm* sound, bool playImmediately);
}

class TESObjectCELL;
class TESWorldSpace;

namespace Workshop {
struct ContextData {
    ContextData(const Actor& actor);

    float position[3];
    float rotation[3];
    unsigned int referenceHandle;
    TESObjectCELL* parentCell;
    TESWorldSpace* worldSpace;
};
void ToggleWorkshopMode(const ContextData& context, TESObjectREFR* reference);
}

namespace PowerArmor {
bool ReferenceHasBattery(TESObjectREFR& reference);
}

enum QuickContainerMode {
    kLoot,
    kInteraction,
    kPowerArmor,
    kFurniture,
    kWorkshop,
    kWorkbench,
    kSteal,
    kStealPowerArmor,
};

class HUDQuickContainerDataModel {
    void OnActivate();
    void TakeSelectedItem();
    void BeforeOpeningAnotherMenu();
    void TransferBestPowerArmorBattery(TESObjectREFR& reference);

    unsigned char modelData[0xd0];
    unsigned int containerHandle;
    unsigned char targetData[0x20];
    QuickContainerMode mode;
    unsigned char inputData[4];
    bool powerArmorQuickContainerEnabled;
};

// src: PC_PDB_2019 0x140a92350
void HUDQuickContainerDataModel::OnActivate() {
    SmartPtr_14000ac90 reference = {NULL};
    ResolveHandle_14000ac90(&containerHandle, reference);
    // The resolver returns a held reference; the smart pointer takes over that hold.
    const NiPointer<TESObjectREFR> container = {reference.ptr};
    switch (mode) {
    case kLoot:
    case kSteal:
        if (container && container->GetInventoryCount(true, false) > 0)
            TakeSelectedItem();
        else
            UIUtils::PlayMenuSound(reinterpret_cast<const BGSSoundDescriptorForm*>(GetCached140c8e910()), true);
        break;
    case kWorkshop: {
        BeforeOpeningAnotherMenu();
        const Workshop::ContextData context(*pPlayer_2);
        Workshop::ToggleWorkshopMode(context, container.get());
        break;
    }
    case kInteraction:
    case kFurniture:
    case kWorkbench: {
        BeforeOpeningAnotherMenu();
        if (!powerArmorQuickContainerEnabled) {
            pPlayer_2->ActivatePickRef();
            break;
        }
        const TESFurniture* furniture = container && container->IsFurniture()
            ? static_cast<const TESFurniture*>(container->GetObjectReference())
            : NULL;
        if (furniture && furniture->IsWorkbench(NULL) && furniture->workbenchType == TESFurniture::kPowerArmor)
            pPlayer_2->DisableInputForPlayer("PowerArmorQuickContainerMenu", 0x924);
        pPlayer_2->ActivatePickRef();
        break;
    }
    case kPowerArmor:
    case kStealPowerArmor:
        if (container && !container->IsActivationBlocked()) {
            if (!PowerArmor::ReferenceHasBattery(*container) && PowerArmor::ReferenceHasBattery(*pPlayer_2)) {
                TransferBestPowerArmorBattery(*container);
            } else {
                BeforeOpeningAnotherMenu();
                pPlayer_2->ActivatePickRef();
            }
        }
        break;
    }
}
}   // namespace ns_HUDQuickContainerDataModel_OnActivate
