// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <intrin.h>

// @f4 0x14126f6c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesManager_ShouldHandleEvent {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14126f6c0 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class ButtonEvent;
class InputEvent;
struct QuickContainerStateEvent;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// The symbol information lists no equality operator for this class; the comparison the game
// makes is on the interned entry pointers, written here as a free inline operator.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class BSFixedStringCS and its member)
class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204b250
    const BSFixedString& QFavoritesMenu();
}

namespace UserEvents
{
    // src: PC_PDB_2019 0x141275d90
    const BSFixedString& QQuickkeys();
    // src: PC_PDB_2019 0x141275d30
    const BSFixedString& QQuickkeyUp();
    // src: PC_PDB_2019 0x141275c10
    const BSFixedString& QQuickkeyDown();
    // src: PC_PDB_2019 0x141275c70
    const BSFixedString& QQuickkeyLeft();
    // src: PC_PDB_2019 0x141275cd0
    const BSFixedString& QQuickkeyRight();
}

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

// src: PDB 1.10.155 (enumeration ACTOR_LIFE_STATE)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// src: PDB 1.10.155 (class ActorState: the state fields)
class ActorState
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

// src: PDB 1.10.155 (class, the second base; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (class, bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PDB 1.10.155 (class PlayerCharacter: its base Actor)
class PlayerCharacter : public Actor
{
};

// src: PDB 1.10.155 (class template BSUntypedPointerHandle: its member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class InventoryItemDisplayData: the first member; the size, 0x18)
class InventoryItemDisplayData
{
public:
    BSFixedStringCS ItemName;

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the destructor)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer
// union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and
// QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (enumeration QuickContainerMode; no enumerator is used here)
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

// src: PC_PDB_2019 0x140a8f960 (the copy constructor); src: PDB 1.10.155 (struct, members)
struct QuickContainerStateData
{
    QuickContainerStateData(const QuickContainerStateData& arOther);

    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;              // 00
    BSPointerHandle<TESObjectREFR> hContainerRef;                      // 88
    BSPointerHandle<TESObjectREFR> hInventoryRef;                      // 8c
    BSFixedStringCS AButtonText;                                       // 90
    BSFixedString ContainerName;                                       // 98
    BSFixedStringCS PerkButtonText;                                    // a0
    int SelectedClipIndex;                                             // a8
    QuickContainerMode eMode;                                          // ac
    bool PerkButtonEnabled;                                            // b0
    bool IsNewContainer;                                               // b1
    bool AddedDroppedItems;                                            // b2
    bool IsLocked;                                                     // b3
    bool ButtonAEnabled;                                               // b4
    bool ButtonXEnabled;                                               // b5
    bool RefreshContainerSize;                                         // b6
    bool ContainerActivated;                                           // b7
};

// src: PDB 1.10.155 (class template BSTOptional: aligned buffer, hasValue and members)
template <class TOptVal>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            Create(arOther.QValue());
        }
    }
    ~BSTOptional()
    {
        if (hasValue)
        {
            DestructValue();
        }
    }

    void ClearValue() { DestructValue(); }
    TOptVal& QValue() { return *static_cast<TOptVal*>(QBuffer()); }
    const TOptVal& QValue() const { return *static_cast<const TOptVal*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    void Create(const TOptVal& arValue)
    {
        new (QBuffer()) TOptVal(arValue);
        OnCreated();
    }
    void DestructValue()
    {
        QValue().~TOptVal();
        OnDestructed();
    }
    const void* QBuffer() const { return &AlignedBuffer; }
    void* QBuffer() { return &AlignedBuffer; }
    void OnCreated() { hasValue = true; }
    void OnDestructed() { hasValue = false; }

    typename std::aligned_storage<sizeof(TOptVal), std::alignment_of<TOptVal>::value>::type AlignedBuffer;
    bool hasValue;
};

// src: PDB 1.10.155 (class template BSTValueEventSink over the kit's BSTEventSink, with
// BSTEventValueData, CopyEventData and DataLock)
template <class TEvent>
class BSTValueEventSink : public BSTEventSink<TEvent>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<QuickContainerStateData> OptionalValue;
        bool EventReceived;
    };

    // src: PDB 1.10.155 (BSTEventValueData CopyEventData(void) const); the game inlines it into its
    // callers.
    BSTEventValueData CopyEventData() const
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    BSTEventValueData EventDataStruct;
    mutable BSSpinLock DataLock;
};

// src: PDB 1.10.155 (class template, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class UI: the member at 0x1e0, QMenuModeCount and GetMenuOpen)
class UI
{
public:
    unsigned int QMenuModeCount() const { return uiMenuMode; }
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint8_t unknown000[0x1e0];
    unsigned int uiMenuMode;  // 1e0
    uint8_t unknown1e4[0x6c];
};

// src: PC_PDB_2019 0x141b20d70 (OtherEventEnabled); src: PDB 1.10.155 (class)
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

// src: PC_PDB_2019 0x140f42a90 (QAllowChangePOV); src: PDB 1.10.155 (class)
class PlayerControls
{
public:
    bool QAllowChangePOV() const;
};

// src: PC_PDB_2019 0x14124e7f0 (QCameraEquals); src: PDB 1.10.155 (class, QCameraEquals; its
// private access and this function's call imply the friend line below)
class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int auiState) const;

    friend class FavoritesManager;
};

// src: PDB 1.10.155 (class InputEvent: virtual slots 0 to 2)
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (class BSInputEventReceiver: virtual slot 0; the size, 0x10)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;

    unsigned int uiCurrInputTimeCount;  // 08
    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (class BSInputEventUser: virtual slots 0 to 2; the member at 0x08; the size,
// 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool InputEventHandlingEnabled;     // 08
    uint8_t unknown009[0x7];
};

// src: PDB 1.10.155 (class BSInputEventSingleUser: bases)
class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
};

// src: PDB 1.10.155 (class FavoritesManager: base and the members at their offsets; the
// intermediate bases and untouched members are one gap)
class FavoritesManager : public BSInputEventSingleUser
{
public:
    // src: PDB 1.10.155 (enumeration FAVORITE_SLOT)
    enum FAVORITE_SLOT
    {
        FS_LEFT_3 = 0,
        FS_LEFT_2 = 1,
        FS_LEFT_1 = 2,
        FS_RIGHT_1 = 3,
        FS_RIGHT_2 = 4,
        FS_RIGHT_3 = 5,
        FS_UP_3 = 6,
        FS_UP_2 = 7,
        FS_UP_1 = 8,
        FS_DOWN_1 = 9,
        FS_DOWN_2 = 10,
        FS_DOWN_3 = 11,
        FS_COUNT = 12
    };

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);

private:
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString&);

public:
    uint8_t unknown020[0x1d0];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;  // 1f0
    uint8_t unknown2c8[0x8];
};

// The singletons' instance pointers, each read at its use through its placeholder: the
// zero-initialised static pinstanceS of each singleton base (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern UI* BSTSingletonSDMBase_pinstanceS_26;                      // UI's pinstanceS (src: PDB 1.10.155)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;    // BSInputEnableManager's pinstanceS (src: PDB 1.10.155)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;         // PlayerControls's pinstanceS (src: PDB 1.10.155)
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;           // PlayerCamera's pinstanceS (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;  // the player (pPlayer, src: PDB 1.10.155)

bool FavoritesManager::ShouldHandleEvent(const InputEvent* apEvent)
{
    UI* pUI = BSTSingletonSDMBase_pinstanceS_26;
    const bool bCanHandleEvent = !(pUI->QMenuModeCount() > 0) &&
        !pUI->GetMenuOpen(InterfaceStrings::QFavoritesMenu()) &&
        BSTSingletonSDMBase_pinstanceS_20->OtherEventEnabled(0x20) && BSTSingletonSDMBase_pinstanceS_85->QAllowChangePOV() &&
        !BSTSingletonSDMBase_pinstanceS_6->QCameraEquals(0xc);
    const bool bPlayerDyingOrDead = pPlayer_2 &&
        (pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DYING ||
         pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DEAD);
    const bool bWorkshopEnabled = Workshop::QEnabled();
    bool bHasQuickContainerEvent = false;
    {
        BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData quickContainerEvent =
            QuickContainerMode.CopyEventData();
        bHasQuickContainerEvent = quickContainerEvent.OptionalValue.QHasValue();
    }

    return bCanHandleEvent && !bPlayerDyingOrDead && !bWorkshopEnabled && !bHasQuickContainerEvent &&
        (apEvent->QUserEvent() == UserEvents::QQuickkeys() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyUp() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyDown() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyLeft() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyRight() ||
         GetQuickkeyIndexFromString(apEvent->QUserEvent()) != FS_COUNT);
}
}   // namespace ns_FavoritesManager_ShouldHandleEvent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141270f30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesManager_Revert {
// src: PC_PDB_2019 0x141270f30 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class BGSConstructibleObject;
class BGSLoadGameBuffer;
class TESBoundObject;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the constructible-object set, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BGSConstructibleObject(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the favorited-components map, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_FavoritesMenu(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// The favorite mods set's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BGSConstructibleObject,
              abFreeMemory);
}

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// The favorited components map's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_FavoritesMenu,
              abFreeMemory);
}

// src: PDB 1.10.155 (the virtual destructor; the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (!uiCount)
            delete this;
    }

private:
    uint8_t unknown008[0x28];
    int iRefCount; // 30
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (base, the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, the dereference, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

namespace DeferredDeleter
{
    // src: PDB 1.10.155 (DeferredDeleter::Add, the NiPointer<QueuedFile> overload: its name and its parameter's type, the PDB gives no parameter name; no map name)
    void DeferredDeleter_Add_NiPointer_QueuedFile(const NiPointer<QueuedFile>&);
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the protected constructor the array uses, the
// destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class FavoritesManager: the members at their offsets)
class FavoritesManager
{
public:
    void Revert(BGSLoadGameBuffer*);

    uint8_t unknown000[0x90];
    TESBoundObject* StoredFavTypes[12];                                  // 90
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];                    // f0
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA; // 150
    BSTHashMap<const TESBoundObject*, unsigned int, BSTDefaultScatterTable> FavoritedComponents; // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                             // 1b0
};

void FavoritesManager::Revert(BGSLoadGameBuffer*)
{
    FavoriteModsA.Clear(false);
    FavoritedComponents.Clear(false);
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    for (unsigned int uiIndex = 0; uiIndex < 12; ++uiIndex)
    {
        DeferredDeleter::DeferredDeleter_Add_NiPointer_QueuedFile(spBufferedFavGeometryA[uiIndex]);
        spBufferedFavGeometryA[uiIndex] = 0;
    }
    for (BSTArrayIterator<int> iter = WeaponLoadedAmmo.begin(), iterEnd = WeaponLoadedAmmo.end(); iter != iterEnd; ++iter)
        *iter = -1;
}
}   // namespace ns_FavoritesManager_Revert
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141271f10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesMenu_PopulateFavorites {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141271f10 (function name and local)
// src: PDB 1.10.155 (class, member, layout, and names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, member, conversion and dereference)
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value;

        // src: PDB 1.10.155 (class Movie: CreateArray); src: PC_PDB_2019 (the base is a gap here)
        class Movie
        {
        public:
            void CreateArray(Value* apValue);
        };

        // src: PDB 1.10.155 (class Value: the script value; the members; the destructor releases a managed object)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool SetArraySize(void*, unsigned int);
                void ObjectRelease(Value*, void*);

                unsigned char unknown008[0x8];  // the PDB's leading base is a gap here
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetArraySize(unsigned int auiSize) { return pObjectInterface->SetArraySize(mValue.pData, auiSize); }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(QBuffer()); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(QBuffer()) + size; }
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(QBuffer()); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size; }
    T* QBuffer() { return static_cast<T*>(TAllocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(TAllocator::QBuffer()); }
};

// src: PDB 1.10.155 (class PipboyObject)
struct PipboyObject
{
    uint8_t unknown000[0x98];
};

// src: PDB 1.10.155 (class PipboyInventoryData: SortedItems at +0x150; the size, 0x198)
class PipboyInventoryData
{
public:
    // src: PDB 1.10.155 (member template)
    template <class TFunctor>
    void ForEachItem(const TFunctor& arFunc) const;

    uint8_t unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;  // 150
};

// src: PDB 1.10.155 (class PipboyDataManager: InventoryData at +0x358; the size, 0xd48)
class PipboyDataManager
{
public:
    uint8_t unknown000[0x358];
    PipboyInventoryData InventoryData;  // 358
};

// The data manager singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155), which the
// game reads where the code asks for the data manager.
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;

class FavoritesMenu;

// The lambda of this function, written out as the closure the compiler generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the constructor, the captured locals' names; the closure named as the shared map names it)
class lambda_eaef85d283fa556c9c45e047921135dd
{
public:
    lambda_eaef85d283fa556c9c45e047921135dd(FavoritesMenu* _This, Scaleform::GFx::Value& _FavInfoArray)
        : __this(_This), favInfoArray(_FavInfoArray) {}
    int operator()(PipboyObject* apItem) const;

    class FavoritesMenu* __this;
    Scaleform::GFx::Value& favInfoArray;
};

// src: PDB 1.10.155 (PipboyInventoryData::ForEachItem, the instance for this function's lambda; the game inlines it here)
template <>
inline void PipboyInventoryData::ForEachItem<lambda_eaef85d283fa556c9c45e047921135dd>(
    const lambda_eaef85d283fa556c9c45e047921135dd& arFunc) const
{
    for (PipboyObject* pItem : SortedItems)
    {
        if (arFunc(pItem) != BSContainer::Continue)
            break;
    }
}

// src: PDB 1.10.155 (class, member, base; the size, 0x148)
class FavoritesMenu
{
public:
    void PopulateFavorites();

    // base GameMenuBase is a gap; MenuObj at +0x20, pUIMovie at +0x40 (src: PDB 1.10.155)
    uint8_t unknown000[0x20];
    Scaleform::GFx::Value MenuObj;                 // 20
    Ptr<Scaleform::GFx::Movie> pUIMovie;           // 40
};

void FavoritesMenu::PopulateFavorites()
{
    Scaleform::GFx::Value favInfoArray;
    pUIMovie->CreateArray(&favInfoArray);
    favInfoArray.SetArraySize(12);
    BSTSingletonSDMBase_pinstanceS_40->InventoryData.ForEachItem(lambda_eaef85d283fa556c9c45e047921135dd(this, favInfoArray));
    MenuObj.SetMember("favInfoArray", favInfoArray);
}
}   // namespace ns_FavoritesMenu_PopulateFavorites
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
