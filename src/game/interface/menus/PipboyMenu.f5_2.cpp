// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b969b0
namespace ns_nsPipboyMenu_CheckHardcoreFastTravel {
class TESForm {
public:
    virtual ~TESForm();

private:
    char formFields[0x18];
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm* form) const;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }

    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (object)
                object->DecRefCount();
            object = other.object;
            other.object = nullptr;
        }
        return *this;
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    NiPointer<T> get() const;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class PipboyMapData {
public:
    ObjectRefHandle GetTravelLocationRefr(unsigned int locationIndex) const;
};

class PipboyDataManager {
    char dataGroups[0x7f0];

public:
    PipboyMapData mapData;
};

enum DifficultyLevel { kSurvival = 6 };

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
};

class PlayerCharacter : public Actor {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" TESGlobal* HardcoreAllowFastTravelGlobal_DO_pForm;
extern "C" BGSListForm* HardcoreAllowFastTravelList_DO_pForm;
extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

namespace nsPipboyMenu {

// src: PC_PDB_2019 0x140b969b0
bool CheckHardcoreFastTravel(unsigned int locationIndex)
{
    bool allowFastTravel = true;
    if (pPlayer_2->GetDifficultyLevel() == kSurvival && locationIndex != UINT32_MAX) {
        const TESGlobal* restriction = HardcoreAllowFastTravelGlobal_DO_pForm;
        const BGSListForm* travelLocations = HardcoreAllowFastTravelList_DO_pForm;
        bool allowedLocation = false;
        if (restriction)
            allowedLocation = 0.0f == restriction->value;
        if (!allowedLocation && travelLocations) {
            NiPointer<TESObjectREFR> location;
            location = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->mapData.GetTravelLocationRefr(locationIndex).get();
            allowedLocation = travelLocations->GetItemIndex(location.get()) >= 0;
        }
        if (!pPlayer_2->IsOnMount() && !allowedLocation)
            allowFastTravel = false;
    }
    return allowFastTravel;
}

} // namespace nsPipboyMenu
}   // namespace ns_nsPipboyMenu_CheckHardcoreFastTravel
