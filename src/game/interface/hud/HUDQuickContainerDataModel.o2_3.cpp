// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include "shared/BSStaticStringT.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSDecalGroup.h"
#include "types/BSAnimationUpdateData.h"
#include "types/BSFaceGenNiNode.h"
#include "types/BipedAnim.h"
#include "types/BGSDialogueBranch.h"
#include "types/DialogueResponse.h"
#include "MagicTarget.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "NiTransform.h"
#include "types/Projectile.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSScene.h"
#include "types/MagicCaster.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraLock.h"
#include "types/ExtraDataList.h"
#include "IKeywordFormBase.h"
#include "types/InventoryItemDisplayData.h"
#include "NiPointer.h"
#include "types/BSInputEnableManager.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"

// @f4 0x140a946c0  game/interface/hud/HUDQuickContainerDataModel.cpp:553
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140a946c0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types; untouched ranges are
// gaps named by their offset)

class Explosion;
class TESActorBase;
class TESContainer;
class TESTopicInfo;
class TESObjectWEAP;
class TargetEntry;
class TrapData;
class TrapEntry;
class TESModel;
class TESRace;
class hkVector4f;
struct TESObjectCELL;
class hknpBodyId;
template <class T> class BSScrapArray;
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
enum ITEM_REMOVE_REASON {};
namespace MagicSystem { enum CastingSource {}; }
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }


// src: PDB 1.10.155 (class, the nested stack data class)
class BGSInventoryItem
{
public:
    class Stack;
};


// src: PDB 1.10.155 (struct, the flag field)
struct REFR_LOCK
{
    unsigned char cBaseLevel;       // 00
    uint8_t unknown001[0x7];
    class TESKey* pKey;             // 08
    char cFlags;                    // 10
    uint8_t unknown011[0x7];
};


// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class TBO_InstanceData;


// src: PDB 1.10.155 (member, the dereference): a private stand-in because the shared header for this type is not used here
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};



// src: PDB 1.10.155 (bases, members, virtual slots 74 to 197 and the methods the code calls): a private stand-in
// because the shared header emits no virtual list for this class


// src: PDB 1.10.155 (enumeration, the enumerators)
enum QuickContainerMode
{
    LOOT = 0,
    TEAMMATE = 1,
    POWER_ARMOR = 2,
    TURRET = 3,
    WORKSHOP = 4,
    CRAFTING = 5,
    STEALING = 6,
    STEALING_POWER_ARMOR = 7
};

class lambda_9dd40702ab64d94a2bf9bbe3db929d55;

// src: PDB 1.10.155 (class, CalculateMode): the mode lambda is defined in UpdateHUDModel, so it is a friend here
class HUDQuickContainerDataModel
{
    friend class lambda_9dd40702ab64d94a2bf9bbe3db929d55;

private:
    QuickContainerMode CalculateMode(const TESObjectREFR&) const;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and its accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};


template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};


// src: PDB 1.10.155 (struct, the item array member)
struct QuickContainerStateData
{
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA; // 00
    uint8_t unknown088[0x30];
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x8];
};


// a .data global with no name in the shared map: the player (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;


// the singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base (src: PDB 1.10.155), which the game
// reads where the code calls QInstance()
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412c0c10
    bool HasRequiredInventoryForCraftingMenu(TESObjectREFR* apFurniture);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cc980
    bool QActorInPowerArmor(const Actor& arActor);
}

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *&AlignedBuffer; }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};


// src: PDB 1.10.155 (class template, the dereference)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    TESObjectREFR* operator->() const { return pPtr; }
    TESObjectREFR& operator*() const { return *pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor> class BSTCachedCalculation;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's call operator)
class lambda_f59d514123139a09d1879ccdb436b9da
{
public:
    bool operator()() const { return BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(0xc); }
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_f59d514123139a09d1879ccdb436b9da> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_f59d514123139a09d1879ccdb436b9da Functor; // 02
};

class lambda_fd9b4f0cb691fa1011a772ef8bd80d29;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture)
class lambda_170b21eabf05880ff4a60108ac67bcc6
{
public:
    BSTCachedCalculation<lambda_fd9b4f0cb691fa1011a772ef8bd80d29>& nextContainerRef; // 00

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_170b21eabf05880ff4a60108ac67bcc6>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_170b21eabf05880ff4a60108ac67bcc6>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_lambda_170b21ea_operator_call();

    lambda_170b21eabf05880ff4a60108ac67bcc6 Functor; // 10
};

class lambda_db78e9c787e785edc037b9ec235d4bb4;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture)
class lambda_52a60ba7af7eec7b00e29c31aad2fec7
{
public:
    lambda_db78e9c787e785edc037b9ec235d4bb4& getCannotUseDueToCombat; // 00

    bool operator()() const;
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_52a60ba7af7eec7b00e29c31aad2fec7> : protected BSTOptional<bool>
{
public:
    // BSTCachedCalculation<lambda_52a60ba7af7eec7b00e29c31aad2fec7>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    bool& BSTCachedCalculation_lambda_52a60ba7_operator_call();

    lambda_52a60ba7af7eec7b00e29c31aad2fec7 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_9dd40702ab64d94a2bf9bbe3db929d55
{
public:
    QuickContainerMode operator()() const { return __this->CalculateMode(*spnextContainer.BSTCachedCalculation_lambda_170b21ea_operator_call()); }

    HUDQuickContainerDataModel* __this;                                                  // 00
    BSTCachedCalculation<lambda_170b21eabf05880ff4a60108ac67bcc6>& spnextContainer;     // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_9dd40702ab64d94a2bf9bbe3db929d55> : protected BSTOptional<QuickContainerMode>
{
public:
    QuickContainerMode& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_9dd40702ab64d94a2bf9bbe3db929d55 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures in their order and its call operator)
class lambda_5a8bd09f4412894a134f6e6765b59dfb
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_f59d514123139a09d1879ccdb436b9da>& userEventActivationEnabled; // 00
    BSTCachedCalculation<lambda_170b21eabf05880ff4a60108ac67bcc6>& spnextContainer;            // 08
    BSTCachedCalculation<lambda_52a60ba7af7eec7b00e29c31aad2fec7>& cannotUseDueToCombat;       // 10
    BSTCachedCalculation<lambda_9dd40702ab64d94a2bf9bbe3db929d55>& nextQuickContainerMode;      // 18
    QuickContainerStateData& nextQuickContainerData;                                           // 20
};

// src: PDB 1.10.155 0x140a946c0 (the lambda's call operator)
bool lambda_5a8bd09f4412894a134f6e6765b59dfb::operator()() const
{
    // Q14: the result the lambda computes and returns once, kept for the bytes (the PDB lists no such local)
    bool buttonEnabled = userEventActivationEnabled();
    if (buttonEnabled)
    {
        switch (nextQuickContainerMode())
        {
        case LOOT:
        case STEALING:
            buttonEnabled = nextQuickContainerData.ItemDataA.size != 0;
            break;
        case CRAFTING:
            buttonEnabled = UIUtils::HasRequiredInventoryForCraftingMenu(&*spnextContainer.BSTCachedCalculation_lambda_170b21ea_operator_call()) &&
                       !PowerArmor::QActorInPowerArmor(*pPlayer_2) && !cannotUseDueToCombat.BSTCachedCalculation_lambda_52a60ba7_operator_call();
            break;
        case POWER_ARMOR:
        case TURRET:
        case WORKSHOP:
        case STEALING_POWER_ARMOR:
            buttonEnabled = !spnextContainer.BSTCachedCalculation_lambda_170b21ea_operator_call()->IsActivationBlocked();
            break;
        }
    }
    return buttonEnabled;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
