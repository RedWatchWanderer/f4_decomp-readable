// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14126f220
namespace ns_FavoritesMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FavoritesMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FavoritesMenu_lambda_3917b636_operator_call

// @f4 0x14126f270
namespace ns_FavoritesMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FavoritesMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_4b841932_operator_call

// @f4 0x14126f2c0
namespace ns_FavoritesManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    BSTSmallArray(uint32_t auiCount)
    {
        this->uiAllocSize = 0x80000000;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T)))
            size = auiCount;
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    T* begin() { return !size ? 0 : data(); }
    T* end() { return size ? data() + size : 0; }
};

struct EventSourceLock : BSSpinLock {
    EventSourceLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual int ProcessEvent(const Event& arEvent, void* apSource);
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);

    __forceinline BSTEventSource() : bNotifying(false) {}

    EventSourceLock Lock;                    // 00
    BSTArray<BSTEventSink<Event>*> Sinks;    // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisters;     // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;   // 38
    bool bNotifying;                         // 50
};

class BSInputEventReceiver {
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual void PerformInputProcessing(const void* apQueueHead);

    uint32_t uiCurrInputTimeCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : bInputEventHandlingEnabled(true) {}
    virtual bool ShouldHandleEvent(const void* apEvent);

    bool bInputEventHandlingEnabled;
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const void* apQueueHead);
};

class FavoritesManager;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_FavoritesManager = static_cast<T*>(this); }

    uint32_t uiPad;
};

extern char BSTScatterTableKernel_deadbeef_BGSConstructibleObject_BSTSetKeyValuePolicy;
extern char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_TESBoundObject_uint_2;

struct ScatterTableHeader {
    ScatterTableHeader(const void* apEmptyChain)
    {
        uiCapacity = 0;
        uiSize = 0;
        uiFree = 0;
        pEntries = 0;
        pSentinel = apEmptyChain;
    }

    uint32_t uiPad00[3];
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFree;
    const void* pSentinel;
    uint64_t uiPad20;
    uint64_t pEntries;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class QueuedFile;
class TESBoundObject;
class QuickContainerStateEvent;

template <class T>
class BSTValueEventSink {
public:
    BSTValueEventSink();

    char cData[0xd8];
};

namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BGSInventoryInterface {
public:
    char pad00[0x60];
    BSTEventSource<InventoryInterface::FavoriteChangedEvent> FavoriteChangedSource;   // 60
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class FavoritesManager : public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSInputEventSingleUser,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                         public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    FavoritesManager();

    virtual int ProcessEvent(const BGSInventoryListEvent::Event& arEvent, void* apSource);
    virtual int ProcessEvent(const InventoryInterface::FavoriteChangedEvent& arEvent, void* apSource);

    TESBoundObject* StoredFavTypes[12];                     // 090
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];       // 0f0
    ScatterTableHeader FavoriteModsA;                       // 150
    ScatterTableHeader FavoritedComponents;                 // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                // 1b0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;   // 1f0
    bool AllowStimpakUse;                                   // 2c8
};

// src: PC_PDB_2019 0x14126f2c0
FavoritesManager::FavoritesManager()
    : FavoriteModsA(&BSTScatterTableKernel_deadbeef_BGSConstructibleObject_BSTSetKeyValuePolicy), FavoritedComponents(&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_TESBoundObject_uint_2), WeaponLoadedAmmo(12), AllowStimpakUse(true)
{
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    memset(spBufferedFavGeometryA, 0, sizeof(spBufferedFavGeometryA));
    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->FavoriteChangedSource.RegisterSink(this);

    for (int& ammo : WeaponLoadedAmmo)
        ammo = -1;

}
}   // namespace ns_FavoritesManager_ctor

// @f4 0x14126f510
namespace ns_FavoritesManager_dtor {
extern char FavoritesManager_vftable_BSInputEventReceiver;
extern char FavoritesManager_vftable_BSInputEventUser;
extern char FavoritesManager_vftable_BGSInventoryListEvent;
extern char FavoritesManager_vftable_InventoryInterface;
extern char BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable;
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable;
extern char BSInputEventUser_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

struct EventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* sink;
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void* pPlayer_2;

struct RefObject {
    virtual void Release(int flags) = 0;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct Buffer {
    uint32_t flags;
    void* storage;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct Manager {
    void* typeInfo;
    void* unk08;
    void* inputVtable;
    void* unk18;
    void* inventoryVtable;
    void* favoriteVtable;
    void* unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    RefObject* handlers[12];
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    Buffer buffer;
    uint64_t unk1f0;
};

void BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink(void* source, void* sink);
void TESObjectREFR_UnregisterInventoryEventSink(void* source, void* sink);
void BSTValueEventSink_QuickContainerStateEvent_dtor(void* object);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* buffer);
void BSTArrayBase_dtor(void* object);
void BSTScatterTableBase_dtor_FavoritesMenu(void* object);
void BSTScatterTableBase_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy(void* object);
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_dtor(void* object);

// FavoritesManager_dtor: FavoritesManager::~FavoritesManager  // src: PC_PDB_2019 0x14126f510
void FavoritesManager_dtor(Manager* manager)
{
    manager->typeInfo = &FavoritesManager_vftable_BSInputEventReceiver;
    manager->inputVtable = &FavoritesManager_vftable_BSInputEventUser;
    manager->inventoryVtable = &FavoritesManager_vftable_BGSInventoryListEvent;
    manager->favoriteVtable = &FavoritesManager_vftable_InventoryInterface;

    EventSource* source = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    if (source)
        BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink(&source->sink, &manager->favoriteVtable);

    void* context = pPlayer_2;
    if (context)
        TESObjectREFR_UnregisterInventoryEventSink(context, &manager->inventoryVtable);

    BSTValueEventSink_QuickContainerStateEvent_dtor(&manager->unk1f0);

    Buffer* buffer = &manager->buffer;
    void* data = (buffer->flags & 0x80000000u) ? static_cast<void*>(&buffer->storage) : buffer->storage;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(buffer);
        buffer->count = 0;
    }
    BSTArrayBase_dtor(&buffer->count);

    BSTScatterTableBase_dtor_FavoritesMenu(&manager->unk188);
    BSTScatterTableBase_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy(&manager->unk158);

    RefObject** entry = manager->handlers + 12;
    for (int index = 11; index >= 0; --index) {
        RefObject* ref = *--entry;
        if (ref) {
            long remaining = _InterlockedDecrement(&ref->refCount);
            if (remaining == 0)
                ref->Release(1);
        }
    }

    BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_dtor(&manager->unk38);

    manager->favoriteVtable = &BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable;
    manager->inventoryVtable = &BSTEventSink_BGSInventoryListEvent_Event_vftable;
    manager->inputVtable = &BSInputEventUser_vftable;
    BSTSingletonSDMBase_pinstanceS_FavoritesManager = 0;
}
}   // namespace ns_FavoritesManager_dtor

// @f4 0x14126f660
namespace ns_FavoritesManager_RegisterPlayer {
struct FavoritesManager_RegisterPlayer_Manager;
struct FavoritesManager_RegisterPlayer_Part
{
    uint8_t data[8];
};
extern FavoritesManager_RegisterPlayer_Manager* pPlayer_2;
void TESObjectREFR_RegisterInventoryEventSink(FavoritesManager_RegisterPlayer_Manager* manager, FavoritesManager_RegisterPlayer_Part* part);

struct FavoritesManager_RegisterPlayer_Object
{
    uint8_t            unk00[0x20];
    FavoritesManager_RegisterPlayer_Part part; // 0x20
};

// Reasoned: hands the object's part (0x20), or none, to the manager.
void FavoritesManager_RegisterPlayer(FavoritesManager_RegisterPlayer_Object* object)
{
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, object ? &object->part : NULL);
}
}   // namespace ns_FavoritesManager_RegisterPlayer

// @f4 0x14126f690
namespace ns_FavoritesManager_UnregisterPlayer {
// src: PC_PDB_2019 0x14126f690 (declaration types; members are read and written at byte offsets)

namespace BGSInventoryListEvent {
    struct Event;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TESObjectREFR {
public:
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);
};

class PlayerCharacter : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // the player

class FavoritesManagerBase {
public:
    virtual ~FavoritesManagerBase();
    uint8_t unk08[0x18];
};

class FavoritesManager : public FavoritesManagerBase, public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    void UnregisterPlayer();
};

void FavoritesManager::UnregisterPlayer()
{
    if (pPlayer_2) {
        pPlayer_2->UnregisterInventoryEventSink(this);
    }
}
}   // namespace ns_FavoritesManager_UnregisterPlayer

// @f4 0x14126fa80
namespace ns_FavoritesManager_ProcessEvent_BGSInventoryListEvent {
class TESObjectREFR;
class TESBoundObject;
class PipboyObject;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) { this->uiHandle = r.uiHandle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject) throw();
        ~Handle();
        uint32_t uiId;
    };
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

namespace BGSInventoryListEvent
{
    enum Type { kAdd = 0, kChange = 1, kRemove = 2 };
    struct Event
    {
        uint16_t ChangeType;
        ObjectRefHandle hOwner;
        TESBoundObject* pObjAffected;
        uint32_t uiCount;
        uint32_t uiStackId;
    };
}

template <class T> class BSTEventSource;
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

class BSInputEventSingleUser
{
public:
    virtual ~BSInputEventSingleUser();
    char pad08[0x18];
};

class UI
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad000[0x360];
    uint32_t uiFlags;
};

extern ObjectRefHandle hPlayer_2;   // the player's handle
extern UI* pSaveLoadGame;

class FavoritesManager : public BSInputEventSingleUser, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);
    void SetQuickkeyItem(const InventoryInterface::Handle& arItem, uint32_t auiStackId, int aiQuickkey) throw();
    uint32_t GetQuickkeyIndex(const TESBoundObject* apObject) const
    {
        uint32_t uiIndex = 12;
        for (uint32_t i = 0; apObject && uiIndex == 12 && i < 12; ++i)
            if (StoredFavTypes[i] == apObject) uiIndex = i;
        return uiIndex;
    }
private:
    const PipboyObject* GetQuickkeyInvEntry(int aiQuickkey);

    char pad28[0x68];
    TESBoundObject* StoredFavTypes[12];
};

// src: PC_PDB_2019 0x14126fa80
// When the player loses the last of an object that is bound to a quick key and the slot has no inventory entry left,
// re-bind the slot to the object's handle so the favourite is kept.
BSEventNotifyControl FavoritesManager::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.hOwner == hPlayer_2)
    {
        if (!(pSaveLoadGame && pSaveLoadGame->QFlag1()))
        {
            if (arEvent.ChangeType == BGSInventoryListEvent::kRemove)
            {
                uint32_t uiQuickkey = GetQuickkeyIndex(arEvent.pObjAffected);
                if (uiQuickkey != 12 && !GetQuickkeyInvEntry(uiQuickkey))
                    SetQuickkeyItem(InventoryInterface::Handle(hPlayer_2, arEvent.pObjAffected), arEvent.uiStackId, uiQuickkey);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_FavoritesManager_ProcessEvent_BGSInventoryListEvent

// @f4 0x14126fb70
namespace ns_FavoritesManager_ProcessEvent_InventoryInterface {
struct Entry
{
    void* form;
};

struct Player
{
    uint8_t pad[0x360];
    uint32_t flags;
    bool IsFlagged() const { return (flags >> 1) & 1; }
};

extern Player* pSaveLoadGame;

char BGSInventoryItem_GetQuickkeyIndex(Entry* entry, int arg);

class FavoritesManager
{
public:
    virtual void Slot0();
    virtual int SetFavorite(Entry** item);
    uint8_t pad[0x60];
    void* favorites[12];    // 0x68
    void Set(int64_t index, void* form) { if ((uint32_t)index <= 11) favorites[index] = form; }
    void Clear(void* form) { for (int i = 0; i < 12; ++i) if (favorites[i] == form) favorites[i] = 0; }
};

int FavoritesManager::SetFavorite(Entry** item)
{
    if (!pSaveLoadGame || !pSaveLoadGame->IsFlagged())
    {
        char slot = BGSInventoryItem_GetQuickkeyIndex(*item, -1);
        if ((uint8_t)slot <= 11)
        {
            Entry* entry = *item;
            void* form = entry->form;
            int64_t index = slot;
            Clear(form);
            Set(index, form);
        }
    }
    return 0;
}
}   // namespace ns_FavoritesManager_ProcessEvent_InventoryInterface

// @f4 0x14126fc00
namespace ns_FavoritesManager_CanFavorite {
class BGSKeyword;
class TBO_InstanceData;
BGSKeyword* PowerArmor_GetBatteryKeyword() throw();    // PowerArmor::GetBatteryKeyword

enum ENUM_FORM_ID
{
    ENUM_FORM_ID_NONE = 0
};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }

    char pad08[0x1a - 0x08];
    uint8_t formType;               // 0x1a
    char pad1b[0x68 - 0x1b];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void* fullName;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void* keywords;
    uint32_t numKeywords;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
};

class AlchemyItem : public MagicItem
{
};

class FavoritesManager
{
public:
    bool CanFavorite(const TESBoundObject* apObj);
};

// src: PC_PDB_2019 0x14126fc00
bool FavoritesManager::CanFavorite(const TESBoundObject* apObj)
{
    ENUM_FORM_ID eFormType = apObj ? apObj->GetFormType() : ENUM_FORM_ID_NONE;
    bool result = false;
    switch (eFormType)
    {
    case 0x1a:
    case 0x1d:
    case 0x21:
    case 0x22:
    case 0x2b:
    case 0x33:
        result = true;
        break;
    case 0x30:
        result = !static_cast<const AlchemyItem*>(apObj)->HasKeyword(PowerArmor_GetBatteryKeyword(), 0);
        break;
    }
    return result;
}
}   // namespace ns_FavoritesManager_CanFavorite

// @f4 0x14126fec0
namespace ns_FavoritesManager_ClearCurrentAmmoCount {
// The allocator of a BSTSmallArray: inline storage while bit 31 of the capacity is set.  src: modding community (BSTSmallArrayHeapAllocator)
template <uint32_t N>
struct BSTSmallArrayHeapAllocator {
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        char local[N];
    };
};

struct SlotOwner {
    void FavoritesManager_ClearCurrentAmmoCount();

    uint8_t unk00[0x1b0];
    BSTSmallArrayHeapAllocator<48> slots;
};

uint32_t GetCurrentWeaponQuickkey(SlotOwner* owner);

// Clears the owner's current slot (one of twelve).
void SlotOwner::FavoritesManager_ClearCurrentAmmoCount() {
    uint32_t index = GetCurrentWeaponQuickkey(this);
    if (index <= 11) {
        static_cast<uint32_t*>(slots.GetData())[index] = 0xffffffff;
    }
}
}   // namespace ns_FavoritesManager_ClearCurrentAmmoCount

// @f4 0x14126ff20
namespace ns_FavoritesManager_SetQuickkeyItem_FavoritesMenu {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct IDArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventTarget;

struct EventSender {
    void FavoritesManager_SetQuickkeyItem_FavoritesMenu(EventTarget* target, uint32_t id, uint32_t flags);
    void FavoritesManager_SetQuickkeyItem_BSTArray(EventTarget* target, IDArray* ids, uint32_t flags);
};

// Sends the event for a single ID.
void EventSender::FavoritesManager_SetQuickkeyItem_FavoritesMenu(EventTarget* target, uint32_t id, uint32_t flags) {
    IDArray ids;
    BSTArrayHeapAllocator_ctor(&ids.allocator);
    BSTArrayBase_ctor(&ids.base);
    uint32_t index = ids.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ids.allocator), ids.allocator.capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = static_cast<uint32_t*>(ids.allocator.data) + index;
        if (slot) {
            *slot = id;
        }
    }
    FavoritesManager_SetQuickkeyItem_BSTArray(target, &ids, flags);
    if (ids.allocator.data) {
        ids.allocator.Deallocate();
        ids.base.size = 0;
    }
    BSTArrayBase_dtor(&ids.base);
    BSTArrayHeapAllocator_dtor(&ids.allocator);
}
}   // namespace ns_FavoritesManager_SetQuickkeyItem_FavoritesMenu

// @f4 0x141270000
namespace ns_FavoritesManager_SetQuickkeyItem_BSTArray {
template <class T, class Allocator> class BSTArray;
namespace InventoryInterface { class Handle; }
class FavoritesManager;
class PipboyObject;

class ExtraDataList {
public:
    char GetQuickkeyIndex() const;
};

class BGSInventoryItem {
public:
    struct Stack {
        void* vtable;
        unsigned refCount;
        Stack* next;
        ExtraDataList* extra;
    };
    void* object;
    Stack* stacks;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
    void SetQuickkeyIndex(const unsigned& handle, unsigned stack, char index);
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern unsigned __int64 PipboyInventoryData_HandleIDKeySC;
struct Owner;
void* ScatterTableFindValue(Owner*, const unsigned __int64&);

typedef BSTArray<unsigned, BSTArrayHeapAllocator> UIStacks;
struct SetQuickkeyCapture {
    const InventoryInterface::Handle& handle;
    FavoritesManager* manager;
    int& quickkey;
};
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_2bdf1d2f(const UIStacks*, const SetQuickkeyCapture&);

struct LoadedAmmoArray {
    unsigned capacityFlags;
    union {
        int local[12];
        int* heap;
    } storage;

    int* data() { return (capacityFlags & 0x80000000U) ? storage.local : storage.heap; }
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle&, const UIStacks&, int);

private:
    const PipboyObject* GetQuickkeyInvEntry(int index);
};

// src: PC_PDB_2019 0x141270000
void FavoritesManager::SetQuickkeyItem(const InventoryInterface::Handle& arHandleID,
                                       const UIStacks& arUIStacksA, int aQuickkeyIdx)
{
    const PipboyObject* entry = GetQuickkeyInvEntry(aQuickkeyIdx);
    bool cleared = false;
    if (entry) {
        void* member = ScatterTableFindValue(
            reinterpret_cast<Owner*>(const_cast<PipboyObject*>(entry)), PipboyInventoryData_HandleIDKeySC);
        unsigned handleID = *reinterpret_cast<unsigned*>(static_cast<char*>(member) + 0x18);
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleID);
        unsigned short stackIndex = 0;
        if (item) {
            for (BGSInventoryItem::Stack* stack = item->stacks; !cleared && stack; stack = stack->next, ++stackIndex) {
                if (stack->extra->GetQuickkeyIndex() == aQuickkeyIdx) {
                    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->SetQuickkeyIndex(handleID, stackIndex, -2);
                    cleared = true;
                }
            }
        }
    }
    SetQuickkeyCapture capture = { arHandleID, this, aQuickkeyIdx };
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_2bdf1d2f(&arUIStacksA, capture);
    if (static_cast<unsigned>(aQuickkeyIdx) <= 11) {
        LoadedAmmoArray& weaponLoadedAmmo = *reinterpret_cast<LoadedAmmoArray*>(reinterpret_cast<char*>(this) + 0x1b0);
        weaponLoadedAmmo.data()[static_cast<unsigned>(aQuickkeyIdx)] = -1;
    }
}
}   // namespace ns_FavoritesManager_SetQuickkeyItem_BSTArray

// @f4 0x1412702e0
namespace ns_FavoritesManager_ToggleModFavorite {
// FavoritesManager::ToggleModFavorite (0x1412702e0): adds a mod recipe to the favorites, or removes it if it is
// already there, and plays the matching Pip-Boy sound.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

class BGSConstructibleObject;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

// A set entry: the key is also the value.
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // True if the key is in the table.
    __forceinline bool QContainsKey(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound ? true : false;
    }

    // Removes the key if it is there.
    __forceinline void Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return;
    found:
        entry_type* pNext = pEntry->pNext;
        if (pNext == pSentinel)
        {
            if (pPrev)
                pPrev->pNext = pSentinel;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
            pNext->pNext = 0;
        }
        ++uiFree;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    // Takes a free entry for a displaced chain, or null when the table is full.
    entry_type* GetNewEntry();

    // Stores the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
        if (!pBucket->pNext)
        {
            pBucket->kKey = arValue;
            pBucket->pNext = this->pSentinel;
            --this->uiFree;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->kKey == arKey)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry != this->pSentinel);

        entry_type* pFree = GetNewEntry();
        if (!pFree)
            return false;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
        if (pBucket == pHome)
        {
            pFree->kKey = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            pBucket->pNext = this->pSentinel;
            pBucket->kKey = arValue;
        }
        return true;
    }

    // Adds the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arKey, kFunctor))
            this->Rehash();
    }
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy,
               public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >,
                                                                  8> >
{
};

class FavoritesManager
{
public:
    void ToggleModFavorite(const BGSConstructibleObject* apRecipe);

    char cPad000[0x150];
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA;   // 150
};

// src: PC_PDB_2019 0x1412702e0
void FavoritesManager::ToggleModFavorite(const BGSConstructibleObject* apRecipe)
{
    if (!FavoriteModsA.QContainsKey(apRecipe))
    {
        FavoriteModsA.Insert(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOn");
    }
    else
    {
        FavoriteModsA.Remove(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOff");
    }
}
}   // namespace ns_FavoritesManager_ToggleModFavorite

// @f4 0x1412704b0
namespace ns_FavoritesManager_ToggleComponentFavorite {
extern unsigned char imp_memcpy_s[];
unsigned char BSTScatterTableKernel_SetAt_FavoritesMenu(__int64, __int64, int, __int64, __int64, __int64);
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify(__int64, __int64);
void BSTScatterTableBase_Rehash_FavoritesMenu(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void FavoritesManager_ToggleComponentFavorite(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    unsigned char v1011;
    __int64 v1025;
    unsigned int v1026;
    __int64 v1027;
    int v_lh0;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    int v_lh2;
    unsigned int v1048;
    int v_lh3;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1053;
    __int64 v1054;
    unsigned char v1059;
    __int64 v1068;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned char v1092;
    __int64 v1101;
    __int64 v1102;
    __int64 v1121;
    unsigned int v1122;
    __int64 v1123;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1139;
    __int64 v1140;
    __int64 v1141;
    __int64 v1142;
    __int64 v1143;
    __int64 v1144;
    __int64 v1145;
    __int64 v1146;
    unsigned int v1147;
    __int64 v1148;
    unsigned int v1149;
    __int64 t5;
    __int64 t6;
    __int64 t36;
    __int64 t37;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)(a0) + (__int64)392);
    v1008 = (__int64)((__int64)&v_lh0);
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)((unsigned char)0);
    BSCRC32_GenerateCRC_uint64((__int64)(v1008), (__int64)((__int64)(a1)), (int)((int)(v1009)));
    v1025 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1025 != (__int64)0) {
        v1026 = (unsigned int)(*(int*)((char*)(v1007) + 4));
        v1027 = (unsigned int)(v_lh0);
        v1028 = (unsigned int)(v1026 - (unsigned int)1);
        v1029 = (__int64)(v1028 & v1027);
        t5 = (__int64)(v1029 << (int)1);
        v1030 = (__int64)(v1029 + t5);
        t6 = (__int64)(v1030 << (int)3);
        v1031 = (__int64)(v1025 + t6);
        if (v1031 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1031) + 16) != (__int64)0) {
                LocalL:;
                if ((__int64)*(__int64*)((char*)(v1031)) == v1010) goto LType;
                v1031 = (__int64)(*(__int64*)((char*)(v1031) + 16));
                if (v1031 != (__int64)0) {
                    if (v1031 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto LocalL;
                }
            }
        }
    }
    v1032 = (__int64)((__int64)&v_lh3);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1010);
    v_lh2 = (int)((int)1);
    BSCRC32_GenerateCRC_uint64((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh3);
    v1049 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    v1050 = (__int64)((__int64)&v_lh0);
    v1051 = (__int64)((__int64)&a1);
    v1052 = (__int64)((__int64)&v_lh2);
    v1053 = (unsigned int)(v1048);
    v1054 = (__int64)(v1007);
    v1059 = (unsigned char)BSTScatterTableKernel_SetAt_FavoritesMenu((__int64)(v1054), (__int64)(v1049), (int)((int)(v1053)), (__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    if (v1059 == (unsigned char)0) {
        do {
            v1068 = (__int64)(v1007);
            BSTScatterTableBase_Rehash_FavoritesMenu((__int64)(v1068));
            v1082 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1083 = (__int64)((__int64)&v_lh0);
            v1084 = (__int64)((__int64)&v_lh2);
            v1085 = (__int64)((__int64)&a1);
            v1086 = (unsigned int)(v1048);
            v1087 = (__int64)(v1007);
            v1092 = (unsigned char)BSTScatterTableKernel_SetAt_FavoritesMenu((__int64)(v1087), (__int64)(v1082), (int)((int)(v1086)), (__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
        } while (v1092 == (unsigned char)0);
    }
    v1011 = (unsigned char)((unsigned char)1);
    LCopy:;
    v1101 = (__int64)(v1006 + (__int64)56);
    v1102 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1010);
    *(unsigned char*)((char*)((__int64)&lframe) + 8) = (unsigned char)(v1011);
    BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify((__int64)(v1101), (__int64)(v1102));
    return;
    LType:;
    v1121 = (__int64)((__int64)&a1);
    v1122 = (unsigned int)((unsigned int)0);
    v1123 = (__int64)(v1010);
    BSCRC32_GenerateCRC_uint64((__int64)(v1121), (__int64)(v1123), (int)((int)(v1122)));
    v1137 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1137 == (__int64)0) goto LCopy;
    v1138 = (unsigned int)(*(int*)((char*)(v1007) + 4));
    v1139 = (unsigned int)((int)(a1));
    v1140 = (unsigned int)(v1138 - (unsigned int)1);
    v1141 = (__int64)(v1140 & v1139);
    t36 = (__int64)(v1141 << (int)1);
    v1142 = (__int64)(v1141 + t36);
    t37 = (__int64)(v1142 << (int)3);
    v1143 = (__int64)(v1137 + t37);
    if ((__int64)*(__int64*)((char*)(v1137) + (v1142)*8 + 16) == (__int64)0) goto LCopy;
    v1144 = (unsigned int)((unsigned int)0);
    L141270605:;
    if ((__int64)*(__int64*)((char*)(v1143)) != v1010) {
        v1144 = (__int64)(v1143);
        v1143 = (__int64)(*(__int64*)((char*)(v1143) + 16));
        if (v1143 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto L141270605;
        goto LCopy;
    }
    v1145 = (__int64)(*(__int64*)((char*)(v1143) + 16));
    v1146 = (__int64)(*(__int64*)((char*)(v1007) + 16));
    if (v1145 == v1146) {
        if (v1144 != (__int64)0) {
            *(__int64*)((char*)(v1144) + 16) = (__int64)(v1146);
        }
        *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
        *(int*)((char*)(v1007) + 8) += (int)1;
        goto LCopy;
    }
    v1147 = (unsigned int)((int)24);
    v1148 = (__int64)(v1145);
    *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
    v1149 = (unsigned int)(v1147);
    ((void (*)(__int64, int, __int64, int))((__int64)(*(__int64*)imp_memcpy_s)))((__int64)(v1143), (int)((int)(v1149)), (__int64)(v1148), (int)((int)(v1147)));
    *(__int64*)((char*)(v1145) + 16) = (__int64)((__int64)0);
    *(int*)((char*)(v1007) + 8) += (int)1;
    goto LCopy;
}
}   // namespace ns_FavoritesManager_ToggleComponentFavorite

// @f4 0x141270670
namespace ns_FavoritesManager_IsModFavorite {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

struct SetEntry {
    const void* key;
    SetEntry* next;
};

struct PointerSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;

    SetEntry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }
};

struct Owner {
    uint8_t unk000[0x158];
    PointerSet set;  // +0x158

    bool FavoritesManager_IsModFavorite(const void* key);
};

bool Owner::FavoritesManager_IsModFavorite(const void* key) {
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, key, 0);
    SetEntry* found = 0;
    SetEntry* entry = set.GetEntry(crc);
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != set.sentinel);
    }
    return found ? true : false;
}
}   // namespace ns_FavoritesManager_IsModFavorite

// @f4 0x141270710
namespace ns_FavoritesManager_IsComponentFavorite {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct TESBoundObject {
    uint8_t pad0[104];
};

struct FavoriteComponentEntry {
    TESBoundObject const* key;
    uint8_t pad8[8];
    FavoriteComponentEntry* next;
};

struct FavoriteComponentTable {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    FavoriteComponentEntry* sentinel;
    uint8_t pad18[0x8];
    FavoriteComponentEntry* entries;

    __forceinline FavoriteComponentEntry* find(TESBoundObject const* key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)key, 0);
        FavoriteComponentEntry* result = 0;
        if (entries) {
            FavoriteComponentEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct FavoritesManager {
    uint8_t pad0[0x188];
    FavoriteComponentTable FavoritedComponents;

    bool IsComponentFavorite(TESBoundObject const* apComponent) const;
};

// src: PC_PDB_2019 0x141270710
bool FavoritesManager::IsComponentFavorite(TESBoundObject const* apComponent) const
{
    return FavoritedComponents.find(apComponent) ? true : false;
}
}   // namespace ns_FavoritesManager_IsComponentFavorite

// @f4 0x1412707b0
namespace ns_FavoritesManager_DoesItemProvideComponentForFavoritedItem {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
class TESBoundObject : public TESForm {};
struct ComponentTuple {
    TESForm *first;
    unsigned int second;
};
typedef BSTArray<ComponentTuple, BSTArrayHeapAllocator> ComponentArray;
struct ComponentIterator {
    ComponentTuple *p;
    ComponentIterator(ComponentTuple *a) : p(a) {}
    ComponentTuple *operator->() const { return p; }
    ComponentIterator &operator++() {
        ++p;
        return *this;
    }
    bool operator!=(const ComponentIterator &other) const { return p != other.p; }
};
static inline ComponentIterator begin(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data);
}
static inline ComponentIterator end(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data) + ar.size;
}
class TESObjectMISC : public TESBoundObject {
  public:
    char miscData[0x158 - sizeof(TESBoundObject)];
    ComponentArray *pComponentDataA;
};
struct ComponentEntry {
    const TESBoundObject *key;
    unsigned int value;
    ComponentEntry *next;
};

class ComponentTable {
  public:
    static unsigned int Hash(const TESBoundObject *apKey) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(apKey), 0);
        return hash;
    }
    __forceinline const ComponentEntry *Find(const TESBoundObject *key) const {
        unsigned int hash = Hash(key);
        ComponentEntry *match = nullptr;
        if (entries) {
            ComponentEntry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
    __forceinline bool GetAt(const TESBoundObject *key, unsigned &result) const {
        const ComponentEntry *item = Find(key);
        bool hit = item != nullptr;
        if (hit)
            result = item->value;
        else
            result = 0;
        return hit;
    }

    unsigned int traits, capacity, freeCount, lastFree;
    ComponentEntry *sentinel;
    void *allocator;
    ComponentEntry *entries;
};

class FavoritesManager {
  public:
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const;

    char favoritesState[0x180];
    struct {
        void *policy;
        ComponentTable table;
    } FavoritedComponents;
};

// src: PC_PDB_2019 0x1412707b0
bool FavoritesManager::DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const {
    const unsigned char kMiscItem = 0x23;
    bool bProvides = false;
    if (apItem) {
        unsigned count;
        bProvides = FavoritedComponents.table.GetAt(apItem, count);
        if (!bProvides && apItem->cFormType == kMiscItem) {
            const ComponentArray *pComponents = static_cast<const TESObjectMISC *>(apItem)->pComponentDataA;
            if (pComponents) {
                ComponentIterator it = begin(*pComponents);
                ComponentIterator last = end(*pComponents);
                for (; it != last; ++it) {
                    if (FavoritedComponents.table.GetAt(static_cast<const TESBoundObject *>(it->first),
                                                        count)) {
                        bProvides = true;
                        break;
                    }
                }
            }
        }
    }
    return bProvides;
}
}   // namespace ns_FavoritesManager_DoesItemProvideComponentForFavoritedItem

// @f4 0x141270960
namespace ns_FavoritesManager_SaveGame {
// src: PC_PDB_2019
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSConstructibleObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <class T>
    void Write(T aValue)
    {
        const uint32_t uiSize = iBufferPosition + sizeof(T);
        if (uiSize > iBufferSize)
            ExpandBuffer(uiSize);
        *(T*)(Buffer + iBufferPosition) = aValue;
        iBufferPosition = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* Buffer;               // 08 BGSSaveLoadBuffer
    uint32_t iBufferSize;       // 10
    uint32_t iBufferPosition;   // 14
};

// src: symbol map (BSTScatterTableEntry<const BGSConstructibleObject*, BSTSetKeyValuePolicy>)
struct ConstructibleObjectSetEntry
{
    const BGSConstructibleObject* key;      // 00
    ConstructibleObjectSetEntry* next;      // 08
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>; layout from the code)
struct ConstructibleObjectSet
{
    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const ConstructibleObjectSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
                while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                    ++m_entry;
            }
        }
        iterator(ConstructibleObjectSetEntry* apEntry, ConstructibleObjectSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        const BGSConstructibleObject* operator*() const { return m_entry->key; }

        ConstructibleObjectSetEntry* m_entry;
        ConstructibleObjectSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }

    iterator end() const
    {
        ConstructibleObjectSetEntry* end;
        if (m_entries)
            end = m_entries + m_capacity;
        else
            end = 0;
        return iterator(end, end);
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                        // 04
    uint32_t m_freeCount;                       // 08
    uint32_t m_freeIndex;                       // 0c
    ConstructibleObjectSetEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    ConstructibleObjectSetEntry* m_entries;     // 20
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>)
struct ConstructibleObjectSetMap
{
    uint32_t size() const { return m_table.size(); }

    uint8_t pad00[0x08];
    ConstructibleObjectSet m_table;             // 08
};

// The lambda FavoritesManager::SaveGame passes to ForEach: captures the buffer by reference.  src: reasoned name
struct SaveFavoritedComponentFunctor
{
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap<const TESBoundObject*, uint32_t>; layout from the code)
struct FavoritedComponentTable
{
    void BSTScatterTableBase_ForEachImpl_lambda_23b11a20(const SaveFavoritedComponentFunctor& arFunctor);    // ForEachImpl<lambda>

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint8_t pad0c[0x28 - 0x0c];
};

// src: PC_PDB_2019 (BSTHashMap<const TESBoundObject*, uint32_t, BSTDefaultScatterTable>)
struct FavoritedComponentMap
{
    uint32_t size() const { return m_table.size(); }
    uint8_t pad00[0x08];
    FavoritedComponentTable m_table;    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<int, 12>; layout from the code)
struct LoadedAmmoArray
{
    int32_t operator[](uint32_t auiIndex) const
    {
        const int32_t* pData = (uiCapacity & 0x80000000) ? Local : pHeap;
        return pData[auiIndex];
    }

    uint32_t uiCapacity;        // 00 (top bit: local storage)
    uint32_t pad04;
    union {
        int32_t* pHeap;         // 08
        int32_t Local[12];      // 08
    };
    uint32_t uiSize;            // 38
    uint32_t pad3c;
};

// src: PC_PDB_2019
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x150];
    ConstructibleObjectSetMap FavoriteModsA;        // 150
    FavoritedComponentMap FavoritedComponents;      // 180
    LoadedAmmoArray WeaponLoadedAmmo;               // 1b0
};

// src: PC_PDB_2019 0x141270960
void FavoritesManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveVariableSizedValue(&FavoriteModsA ? FavoriteModsA.size() : 0);
    for (ConstructibleObjectSet::iterator it = FavoriteModsA.m_table.begin(), itEnd = FavoriteModsA.m_table.end(); it != itEnd; ++it)
        apSaveGameBuffer->SaveFormID(*it, 0);
    apSaveGameBuffer->SaveVariableSizedValue(FavoritedComponents.size());
    SaveFavoritedComponentFunctor functor = { apSaveGameBuffer };
    FavoritedComponents.m_table.BSTScatterTableBase_ForEachImpl_lambda_23b11a20(functor);
    const LoadedAmmoArray* pAmmo = &WeaponLoadedAmmo;
    const uint32_t uiCount = pAmmo ? WeaponLoadedAmmo.uiSize : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apSaveGameBuffer->Write(WeaponLoadedAmmo[i]);
}
}   // namespace ns_FavoritesManager_SaveGame

// @f4 0x141270af0
namespace ns_FavoritesManager_LoadGame {
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  void LoadDataEndian(void *, unsigned, unsigned);
};

// The lookup takes only the numeric ID and returns the form for a runtime cast.
extern TESForm *TESForm_GetFormByNumericID(unsigned aiSearchID);
class BGSConstructibleObject : public TESForm {};
class TESBoundObject : public TESForm {};
class BGSComponent : public TESBoundObject {};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
// Both rehash calls receive the embedded scatter table as their only argument.
extern void BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(void *);
extern void BSTScatterTableBase_Rehash_FavoritesMenu(void *);

struct ModEntry {
  typedef unsigned Mask;
  const BGSConstructibleObject *key;
  ModEntry *next;
  ModEntry(const BGSConstructibleObject *k, const unsigned &, ModEntry *n)
      : key(k), next(n) {}
  void update(const unsigned &) {}
  static void rehash(void *p) { BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(p); }
};

struct ComponentEntry {
  // Q14: The component lookup widens the mask separately from the hash.
  typedef const size_t &Mask;
  const TESBoundObject *key;
  unsigned count;
  ComponentEntry *next;
  ComponentEntry(const TESBoundObject *k, const unsigned &v, ComponentEntry *n)
      : key(k), count(v), next(n) {}
  void update(const unsigned &value) { count = value; }
  static void rehash(void *p) { BSTScatterTableBase_Rehash_FavoritesMenu(p); }
};

template <class E, class K> struct FavoriteTable {
  unsigned policy, capacity, freeCount, freeIndex;
  E *sentinel;
  void *allocator;
  E *entries;

  static unsigned hash(K key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }

  __forceinline E *freeSlot(E *cells, unsigned mask) {
    unsigned remaining = freeCount;
    E *slot = 0;
    if (!remaining)
      return 0;
    do {
      const unsigned previous = --freeIndex;
      freeIndex = previous & mask;
      E *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = remaining - 1;
    return slot;
  }

  __forceinline bool insert(E *cells, size_t h, K key, const unsigned &value) {
    if (!cells)
      return false;
    typename E::Mask mask = capacity - 1;
    E *home = cells + (h & mask);
    if (!home->next) {
      new (home) E(key, value, sentinel);
      --freeCount;
      return true;
    }
    E *cur = home;
    do {
      if (cur->key == key) {
        cur->update(value);
        return true;
      }
      cur = cur->next;
    } while (cur != sentinel);
    E *slot = freeSlot(cells, capacity - 1);
    if (!slot)
      return false;
    E *prev = cells + (size_t(hash(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) E(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(E), home, sizeof(E));
      prev->next = slot;
      new (home) E(key, value, sentinel);
    }
    return true;
  }

  __forceinline void add(K key, const unsigned &value) {
    unsigned h = hash(key);
    while (!insert(entries, h, key, value))
      E::rehash(this);
  }
};

// The resize call takes the small array with twelve inline integers.
class IntArraySmall48 {
public:
  struct Storage {
    unsigned capacity;
    union {
      int *heap;
      int local[12];
    };
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Storage buffer;
  };
  BSTArrayBase elements;
  bool SetSize(unsigned aiNewSize);
  int *data() {
    return (buffer.capacity & 0x80000000u) ? buffer.local : buffer.heap;
  }
};

template <class T> static inline T *loadForm(BGSLoadGameBuffer *buffer) {
  unsigned id = 0;
  buffer->LoadFormID(id);
  return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}

class QueuedFile;
namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BSInputEventSingleUser {
public:
  virtual ~BSInputEventSingleUser();
  unsigned char inputState[0x18];
};

class FavoritesManager :
    public BSInputEventSingleUser,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
  TESBoundObject *StoredFavTypes[12];
  QueuedFile *spBufferedFavGeometryA[12];
  struct {
    void *policy;
    FavoriteTable<ModEntry, const BGSConstructibleObject *> table;
  } FavoriteModsA;
  struct {
    void *policy;
    FavoriteTable<ComponentEntry, const TESBoundObject *> table;
  } FavoritedComponents;
  IntArraySmall48 WeaponLoadedAmmo;
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141270af0
void FavoritesManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned mods = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < mods; ++i) {
    BGSConstructibleObject *mod =
        loadForm<BGSConstructibleObject>(apLoadGameBuffer);
    FavoriteModsA.table.add(mod, 0);
  }
  unsigned components = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < components; ++i) {
    unsigned compUseCount;
    BGSComponent *component = loadForm<BGSComponent>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&compUseCount, sizeof(compUseCount),
                                     sizeof(compUseCount));
    FavoritedComponents.table.add(component, compUseCount);
  }
  if (apLoadGameBuffer->GetVersion() >= 62) {
    unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    WeaponLoadedAmmo.SetSize(count);
    for (unsigned i = 0; i < count; ++i)
      apLoadGameBuffer->LoadDataEndian(WeaponLoadedAmmo.data() + i, 4, 4);
  }
}
}   // namespace ns_FavoritesManager_LoadGame

// @f4 0x141271480
namespace ns_FavoritesManager_GetQuickkeyIndexFromString {
struct StringHandle {
    const char* data;
};

struct NameKey {
    const char* pooled;
};

extern unsigned int UserEvents_QQuickkey1_local_static_guard;
extern StringHandle UserEvents_QQuickkey1_Quickkey1Str;
extern unsigned int UserEvents_QQuickkey2_local_static_guard;
extern StringHandle UserEvents_QQuickkey2_Quickkey2Str;

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_UserEvents_QQuickkey1_Quickkey1Str();
void atexit_UserEvents_QQuickkey2_Quickkey2Str();
int atexit_atonexit(void (*function)());
NameKey* UserEvents_QQuickkey3();
NameKey* UserEvents_QQuickkey4();
NameKey* UserEvents_QQuickkey5();
NameKey* UserEvents_QQuickkey6();
NameKey* UserEvents_QQuickkey7();
NameKey* UserEvents_QQuickkey8();
NameKey* UserEvents_QQuickkey9();
NameKey* UserEvents_QQuickkey10();
NameKey* UserEvents_QQuickkey11();
NameKey* UserEvents_QQuickkey12();

int FavoritesManager_GetQuickkeyIndexFromString(void* unused, NameKey* key)
{
    int result = 12;
    if ((UserEvents_QQuickkey1_local_static_guard & 1) == 0) {
        UserEvents_QQuickkey1_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QQuickkey1_Quickkey1Str, "Quickkey1");
        atexit_atonexit(atexit_UserEvents_QQuickkey1_Quickkey1Str);
    }
    if (key->pooled == UserEvents_QQuickkey1_Quickkey1Str.data) {
        result = 0;
    } else {
        if ((UserEvents_QQuickkey2_local_static_guard & 1) == 0) {
            UserEvents_QQuickkey2_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QQuickkey2_Quickkey2Str, "Quickkey2");
            atexit_atonexit(atexit_UserEvents_QQuickkey2_Quickkey2Str);
        }
        if (key->pooled == UserEvents_QQuickkey2_Quickkey2Str.data) {
            result = 1;
        } else if (key->pooled == UserEvents_QQuickkey3()->pooled) {
            result = 2;
        } else if (key->pooled == UserEvents_QQuickkey4()->pooled) {
            result = 3;
        } else if (key->pooled == UserEvents_QQuickkey5()->pooled) {
            result = 4;
        } else if (key->pooled == UserEvents_QQuickkey6()->pooled) {
            result = 5;
        } else if (key->pooled == UserEvents_QQuickkey7()->pooled) {
            result = 6;
        } else if (key->pooled == UserEvents_QQuickkey8()->pooled) {
            result = 7;
        } else if (key->pooled == UserEvents_QQuickkey9()->pooled) {
            result = 8;
        } else if (key->pooled == UserEvents_QQuickkey10()->pooled) {
            result = 9;
        } else if (key->pooled == UserEvents_QQuickkey11()->pooled) {
            result = 10;
        } else if (key->pooled == UserEvents_QQuickkey12()->pooled) {
            result = 11;
        }
    }
    return result;
}
}   // namespace ns_FavoritesManager_GetQuickkeyIndexFromString

// @f4 0x141271670
namespace ns_FavoritesManager_GetQuickkeyInvEntry {
struct Item;
struct Result;

// The search state handed to the visitor.
struct Search
{
    uint32_t*          id;     // 0x00
    Result** result; // 0x08
};

uint32_t FavoritesMenu_lambda_d420987b_operator_call(Search* search, Item* item); // 1 to continue

struct Manager
{
    Item** begin() { return size == 0 ? NULL : items; }
    Item** end() { return size == 0 ? NULL : items + size; }

    uint8_t          unk000[0x4A8];
    Item** items; // 0x4A8
    uint64_t         unk4B0;
    uint32_t         size;  // 0x4B8
};

extern Manager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

// Finds the result for the id among the manager's items.
Result* FavoritesManager_GetQuickkeyInvEntry(void* unused, uint32_t id)
{
    Result* result = NULL;
    Search search;
    search.id = &id;
    search.result = &result;
    for (Item* item : *BSTSingletonSDMBase_pinstanceS_PipboyDataManager)
    {
        if (FavoritesMenu_lambda_d420987b_operator_call(&search, item) != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_FavoritesManager_GetQuickkeyInvEntry

// @f4 0x141271db0
namespace ns_FavoritesMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void FavoritesMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "useQuickkey", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 2);
}
}   // namespace ns_FavoritesMenu_MapCodeObjectFunctions

// @f4 0x141271e00
namespace ns_FavoritesMenu_Call {
namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_UInt = 4,
        VT_String = 6,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsString() const { return GetType() == VT_String; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The player's favorites and quick keys.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool UseQuickkeyItem(int key);
};
// The favorites manager.  src: PC_PDB_2019 (FavoritesManager* pinstanceS)
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The favorites wheel.  src: PC_PDB_2019 (class name)
class FavoritesMenu : public GameMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Answers the favorites menu's movie: callback 0 uses the quick key it passes and closes the menu, 1 closes it, 2
// plays the sound it names.
// src: PC_PDB_2019 0x141271e00
void FavoritesMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt()) {
            BSTSingletonSDMBase_pinstanceS_FavoritesManager->UseQuickkeyItem(params.pArgs[0].GetUInt());
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        }
        break;
    case 1: {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        break;
    }
    case 2:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    }
}
}   // namespace ns_FavoritesMenu_Call

// @f4 0x141271eb0
namespace ns_FavoritesMenu_CanHandleWhenDisabled {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
extern char atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr[];
extern char* UserEvents_QPrimaryAttack_PrimaryAttackStr;
extern uint32_t UserEvents_QPrimaryAttack_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FavoritesMenu_CanHandleWhenDisabled(char* arg0, char* arg1)
{
    uint32_t value1 = UserEvents_QPrimaryAttack_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QPrimaryAttack_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QPrimaryAttack_PrimaryAttackStr, "PrimaryAttack");
        atexit_atonexit(atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr);
    }
    char* value6 = UserEvents_QPrimaryAttack_PrimaryAttackStr;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace ns_FavoritesMenu_CanHandleWhenDisabled

// @f4 0x141272010
namespace ns_FavoritesMenu_lambda_7baf8f77_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FavoritesMenu_lambda_7baf8f77_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_7baf8f77_operator_call

// @f4 0x141272040
namespace ns_FavoritesMenu_lambda_f009e72b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FavoritesMenu_lambda_f009e72b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_f009e72b_operator_call

// @f4 0x141272060
namespace ns_GetCurrentWeaponQuickkey {
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer_2;

extern "C" void Actor_GetCurrentWeapon(void* manager, void* result, uint32_t type);
extern "C" uint32_t TESObjectREFR_GetInventoryItemStack(void* manager, void* result);
extern "C" void* TESObjectREFR_GetInventoryItem(void* manager, void* key);
extern "C" uint8_t BGSInventoryItem_GetQuickkeyIndex(void* object, uint32_t value);

struct RefCountedHandle
{
    virtual void unk00(uint32_t flags);
    long refCount;
};

struct LocalResult
{
    void* first;
    RefCountedHandle* second;
};

int GetCurrentWeaponQuickkey()
{
    LocalResult result;
    int status = 12;

    Actor_GetCurrentWeapon(pPlayer_2, &result, BGSEquipIndex_DEFAULT);
    if (result.first != 0)
    {
        uint32_t key = TESObjectREFR_GetInventoryItemStack(pPlayer_2, &result);
        void* found = TESObjectREFR_GetInventoryItem(pPlayer_2, result.first);
        if (found != 0)
            status = (int8_t)BGSInventoryItem_GetQuickkeyIndex(found, key);
    }

    RefCountedHandle* handle = result.second;
    if (handle != 0 && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);

    return status;
}
}   // namespace ns_GetCurrentWeaponQuickkey

// @f4 0x141272120
namespace ns_FavoritesMenu_lambda_7ef4ad81_operator_call {
extern "C" char ExtraDataList_GetQuickkeyIndex(void* self);
extern "C" void BGSInventoryInterface_SetQuickkeyIndex(void* a, void* b, uint16_t c, uint8_t d);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct Cls {
    int* unk00;
    void* unk08;
    uint16_t* unk10;
    uint8_t* unk18;
};

extern "C" bool FavoritesMenu_lambda_7ef4ad81_operator_call(Cls* self, void* arg)
{
    char result = ExtraDataList_GetQuickkeyIndex(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x18));
    int v = static_cast<int>(result);
    if (v == *self->unk00) {
        BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self->unk08, *self->unk10, 0xfe);
        *self->unk18 = 1;
    }
    ++*self->unk10;
    return *self->unk18 == 0;
}
}   // namespace ns_FavoritesMenu_lambda_7ef4ad81_operator_call

// @f4 0x1412721a0
namespace ns_FavoritesMenu_lambda_2bdf1d2f_operator_call {
// src: PC_PDB_2019 0x1412721a0
// Clears the previous quickkey slot for an inventory stack and assigns a new quickkey index.

class BGSInventoryInterface
{
public:
    char GetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID);
    void SetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID, char aIndex);
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct QuickkeySlotArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        uint32_t* heapData;
        uint32_t localData[12];
    };

    uint32_t* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? localData : heapData;
    }
};

struct FavoritesMenuData
{
    uint8_t pad00[0x1b0];
    QuickkeySlotArray quickkeySlots;
};

struct QuickkeyUpdateFunctor
{
    const unsigned int* pHandleID;
    FavoritesMenuData* pMenu;
    const char* pNewIndex;

    int FavoritesMenu_lambda_2bdf1d2f_operator_call(unsigned int auiStackID) const;
};

int QuickkeyUpdateFunctor::FavoritesMenu_lambda_2bdf1d2f_operator_call(unsigned int auiStackID) const
{
    unsigned int oldIndex = static_cast<unsigned int>(static_cast<int>(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetQuickkeyIndex(*pHandleID, auiStackID)));
    if (oldIndex <= 11)
    {
        pMenu->quickkeySlots.Data()[oldIndex] = 0xffffffffu;
    }
    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->SetQuickkeyIndex(*pHandleID, auiStackID, *pNewIndex);
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_2bdf1d2f_operator_call

// @f4 0x141272250
namespace ns_FavoritesMenu_lambda_d420987b_operator_call {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, PipboyObject::GetPrimitiveMember key type
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString PipboyInventoryData_FavoriteKeySC;

// src: RTTI and the PipboyObject::GetPrimitiveMember<uint32_t> specialization
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    uintptr_t reserved0;
    uintptr_t reserved1;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

// src: reasoned names from the member lookup's bucket and collision chain
struct PipboyMember {
    BSFixedString key;
    PipboyValue* value;
};

struct PipboyMemberBucket {
    PipboyMember member;
    const PipboyMemberBucket* next;
};

struct PipboyMemberTable {
    struct Iterator {
        explicit Iterator(const PipboyMemberBucket* bucket = nullptr) : entry(bucket) {}

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const PipboyMember* operator->() const { return &entry->member; }

        const PipboyMemberBucket* entry;
    };

    Iterator Find(const BSFixedString& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);

        const PipboyMemberBucket* entry = buckets;
        if (!entry)
            return Iterator();

        // Q14: Widen the hash before applying the bucket mask.
        const size_t index = static_cast<size_t>(hash) & (bucketCount - 1);
        entry += index;
        if (!entry || !entry->next)
            return Iterator();

        Iterator found;
        do {
            if (entry->member.key == key) {
                found = Iterator(entry);
                break;
            }
        } while ((entry = entry->next) && entry != end);

        return found;
    }

    uintptr_t reserved0;
    uint32_t reserved1;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeOffset;
    const PipboyMemberBucket* end;
    uintptr_t allocatorState;
    const PipboyMemberBucket* buckets;
};

// src: RTTI
class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        const PipboyMemberTable::Iterator member = members.Find(key);
        if (member != PipboyMemberTable::Iterator())
            return static_cast<const PipboyPrimitiveValue<T>*>(member->value);
        return nullptr;
    }

private:
    PipboyMemberTable members;
};

// src: reasoned names from the ID comparison and the result assignment
struct FavoriteLookup {
    const uint32_t& itemId;
    const PipboyObject*& result;
};

// src: PC_PDB_2019 0x141272250
bool FavoritesMenu_lambda_d420987b_operator_call(const FavoriteLookup& capture, const PipboyObject* apEntry)
{
    const PipboyPrimitiveValue<uint32_t>* value = apEntry->GetPrimitiveMember<uint32_t>(PipboyInventoryData_FavoriteKeySC);
    if (value && value->value == capture.itemId)
        capture.result = apEntry;
    return capture.result == nullptr;
}
}   // namespace ns_FavoritesMenu_lambda_d420987b_operator_call

// @f4 0x141272320
namespace ns_FavoritesMenu_lambda_298f7e05_operator_call {
// Game/Interface/Menus/FavoritesMenu.cpp
// FavoritesManager::DoesItemProvideComponentForFavoritedItem, local lambda body.

// src: PC_PDB_2019 0x141272320
// <lambda_298f7e052164680504a7b8cc5a141b62>::operator()
// (TESBoundObject const*, unsigned __int64)

struct TESBoundObject;

void BSCRC32_GenerateCRC_uint64(unsigned int* apuiCrc, unsigned __int64 aKey, unsigned int auiSeed);

// Key/value storage plus overflow chain of a scatter-table entry. // src: PDB 1.10.155
struct FavoriteComponentEntry
{
    const TESBoundObject* apForm;   // 0x00
    unsigned int uiCount;           // 0x08
    FavoriteComponentEntry* pNext;  // 0x10
};

// Scatter table of favorited components keyed by form. // src: PDB 1.10.155
struct FavoriteComponentTable
{
    char Reserved[0xC];
    unsigned int uiSize;                  // 0x0C
    unsigned int uiFree;                  // 0x10
    unsigned int uiLastFree;              // 0x14
    FavoriteComponentEntry* pTerminator;  // 0x18
    char Gap20[8];
    FavoriteComponentEntry* pTable;  // 0x28
};

// Favorites manager up to its favorited component table. // src: PDB 1.10.155
struct FavoriteComponentManager
{
    char Reserved[0x180];
    FavoriteComponentTable FavoritedComponents;  // 0x180
};

// Captured variables of the lambda. // src: PDB 1.10.155
struct DoesItemProvideComponentFunctor
{
    const FavoriteComponentManager* apManager;  // 0x00
    unsigned int* puiComponentFavCount;         // 0x08
    bool* pFoundComponent;                      // 0x10
};

int FavoritesMenu_lambda_298f7e05_operator_call(const DoesItemProvideComponentFunctor* apFunctor, const TESBoundObject* apComponent, unsigned __int64 aValue)
{
    unsigned int* puiFavCount = apFunctor->puiComponentFavCount;
    const FavoriteComponentTable* pTable = &apFunctor->apManager->FavoritedComponents;

    unsigned int uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, (unsigned __int64)apComponent, 0);

    FavoriteComponentEntry* pFound = nullptr;
    if (pTable->pTable != nullptr)
    {
        FavoriteComponentEntry* pEntry = &pTable->pTable[uiHash & (unsigned __int64)(pTable->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
        scan:
            if (pEntry->apForm == apComponent)
            {
                pFound = pEntry;
            }
            else
            {
                pEntry = pEntry->pNext;
                if (pEntry != nullptr && pEntry != pTable->pTerminator)
                    goto scan;
            }
        }
    }

    const bool bFound = pFound != nullptr;
    if (bFound)
    {
        *puiFavCount = pFound->uiCount;
        *apFunctor->pFoundComponent = bFound ? true : false;
    }

    return !*apFunctor->pFoundComponent;
}
}   // namespace ns_FavoritesMenu_lambda_298f7e05_operator_call

// @f4 0x1412723f0
namespace ns_FavoritesMenu_lambda_1cbf6be0_operator_call {
void BGSSaveGameBuffer_SaveFormID_TESForm(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FavoritesMenu_lambda_1cbf6be0_operator_call(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(v1);
    BGSSaveGameBuffer_SaveFormID_TESForm(v2, p1, 0);
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_1cbf6be0_operator_call

// @f4 0x141272430
namespace ns_FavoritesMenu_lambda_23b11a20_operator_call {
// A growable byte buffer whose element cursor is a byte offset.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t count;     // +0x14
};

// The object holding the buffer pointer.  src: reasoned name
struct BufferOwner {
    ByteBuffer* buffer;   // +0x00
};

// The chunk appended before the value.  src: reasoned name
struct Chunk;

void BGSSaveGameBuffer_SaveFormID_TESForm(ByteBuffer* buffer, Chunk* chunk, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t count);

// Appends the chunk and a 32-bit value.  src: reasoned name
int FavoritesMenu_lambda_23b11a20_operator_call(BufferOwner** self, Chunk** chunk, uint32_t* value)
{
    BGSSaveGameBuffer_SaveFormID_TESForm((*self)->buffer, *chunk, false);

    uint32_t entry = *value;
    ByteBuffer* buffer = (*self)->buffer;

    uint32_t newCount = buffer->count + 4;
    if (newCount > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newCount);

    *(uint32_t*)(buffer->data + buffer->count) = entry;
    buffer->count = newCount;

    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_23b11a20_operator_call

// @f4 0x1412724c0
namespace ns_FavoritesMenu_lambda_91747953_operator_call {
struct TableId;
void TableId_Lookup(TableId* id);   // src: symbol map (name as bound by the checker)

struct Holder
{
    int value;
};

struct Source
{
    uint64_t handle;    // 0x00
};

extern uint32_t hPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t BGSInventoryItem_GetStackCount(Source* source);
int8_t BGSInventoryItem_GetQuickkeyIndex(Source* source, uint32_t index);
Holder* InventoryInterface_Handle_ctor_TESBoundObject(Holder* out, uint32_t* key, uint64_t handle);
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, Holder* holder, uint32_t index, uint8_t flag);

struct Slots
{
    char pad00[0x90];
    uint64_t slot[12];      // 0x90
};

struct Equipper
{
    uint32_t* usedMask;         // 0x00
    Slots* slots;     // 0x08

    int FavoritesMenu_lambda_91747953_operator_call(Source* source);
};

int Equipper::FavoritesMenu_lambda_91747953_operator_call(Source* source)
{
    uint32_t count = BGSInventoryItem_GetStackCount(source);
    for (uint32_t i = 0; i < count; ++i)
    {
        int slot = BGSInventoryItem_GetQuickkeyIndex(source, i);
        if (slot == -1 || slot == -2)
            continue;
        uint32_t bit = 1u << slot;
        if (*usedMask & bit)
        {
            uint32_t key = hPlayer_2;
            Holder tmp;
            BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, InventoryInterface_Handle_ctor_TESBoundObject(&tmp, &key, source->handle), i, 0xfe);
            TableId_Lookup((TableId*)&tmp);
        }
        else
        {
            *usedMask |= bit;
            uint64_t handle = source->handle;
            Slots* table = slots;
            for (int k = 0; k < 12; ++k)
                if (table->slot[k] == handle)
                    table->slot[k] = 0;
            if ((uint32_t)slot <= 11)
                table->slot[slot] = handle;
        }
    }
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_91747953_operator_call

// @f4 0x141272a80
namespace ns_FavoritesMenu_lambda_f02355a9_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FavoritesMenu_lambda_f02355a9_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_FavoritesMenu_lambda_f02355a9_operator_call

// @f4 0x141272b00
namespace ns_FavoritesMenu_lambda_d0059939_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FavoritesMenu_lambda_d0059939_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FavoritesMenu_lambda_d0059939_operator_call

// @f4 0x141272b80
namespace ns_FavoritesMenu_lambda_88ae3bb1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FavoritesMenu_lambda_88ae3bb1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FavoritesMenu_lambda_88ae3bb1_operator_call

// @f4 0x141272c10
namespace ns_FavoritesMenu_lambda_41840e23_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FavoritesMenu_lambda_41840e23_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_41840e23_operator_call

// @f4 0x141272c60
namespace ns_FavoritesMenu_lambda_41840e23_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FavoritesMenu_lambda_41840e23_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_41840e23_helper_func_cdecl

// @f4 0x141272ce0
namespace ns_FavoritesMenu_lambda_71b9b4ca_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FavoritesMenu_lambda_71b9b4ca_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_71b9b4ca_operator_call

// @f4 0x141272d00
namespace ns_FavoritesMenu_lambda_71b9b4ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FavoritesMenu_lambda_71b9b4ca_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_71b9b4ca_helper_func_cdecl

// @f4 0x141272d50
namespace ns_FavoritesMenu_lambda_af817ee8_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FavoritesMenu_lambda_af817ee8_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_af817ee8_operator_call

// @f4 0x141272da0
namespace ns_FavoritesMenu_lambda_af817ee8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FavoritesMenu_lambda_af817ee8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_FavoritesMenu_lambda_af817ee8_helper_func_cdecl

// @f4 0x141272e20
namespace ns_FavoritesMenu_lambda_e07637ce_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int FavoritesMenu_lambda_e07637ce_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_e07637ce_operator_call

// @f4 0x141272e60
namespace ns_FavoritesMenu_lambda_4712f1c6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int FavoritesMenu_lambda_4712f1c6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_FavoritesMenu_lambda_4712f1c6_operator_call

// @f4 0x141272f50
namespace ns_FavoritesMenu_lambda_59bd0590_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FavoritesMenu_lambda_59bd0590_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_FavoritesMenu_lambda_59bd0590_operator_call

// @f4 0x141272f80
namespace ns_BSCRC32_CRC_TESBoundObject_FavoritesMenu {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESBoundObject_FavoritesMenu: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESBoundObject_FavoritesMenu(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESBoundObject_FavoritesMenu

// @f4 0x141272fa0
namespace ns_BSCRC32_CRC_TESBoundObject_BSIntToType_FavoritesMenu {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESBoundObject_BSIntToType_FavoritesMenu(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESBoundObject_BSIntToType_FavoritesMenu

// @f4 0x141272fc0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct ScatterTableEntry
{
    uint64_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141273080
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor

// @f4 0x141273150
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_0449f1fc {
extern "C" int FavoritesMenu_lambda_eaef85d2_operator_call(void* functorFunc, void* element);

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PipboyObjectArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    char* begin() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data;
        return p;
    }

    char* end() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data + 8 * (uint64_t)base.size;
        return p;
    }
};

// src: PDB 1.10.155  BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda>
int BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_0449f1fc(PipboyObjectArray* self, void* functor)
{
    char* pBuffer = self->begin();
    char* end = self->end();
    if (pBuffer != end)
    {
        int result;
        do
        {
            result = FavoritesMenu_lambda_eaef85d2_operator_call(*(void**)functor, *(void**)pBuffer);
            if (result != 1)
                break;
            pBuffer += 8;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_0449f1fc

// @f4 0x1412731c0
namespace ns_BSTSetBase_ForEach_BGSConstructibleObject {
class BGSConstructibleObject : public TESForm
{
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// The lambda passed to ForEach (captures the buffer by reference): save every recipe's form ID.
struct SaveRecipeFunctor
{
    BSContainer::ForEachResult operator()(const BGSConstructibleObject* const& arpRecipe) const
    {
        rpSaveGameBuffer->SaveFormID(arpRecipe, 0);
        return BSContainer::kContinue;
    }
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

typedef BSTSetBase<BSTSetTraits<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<SaveRecipeFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412731c0
void BSTSetBase_ForEach_BGSConstructibleObject(const TargetSet* apSet, const SaveRecipeFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_BGSConstructibleObject

// @f4 0x141273270
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_2bdf1d2f {
struct IntArray
{
    int32_t* data;
    uint64_t unk08;
    uint32_t count;

    int32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }

    int32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct FlagArray
{
    uint8_t unk00[0x1b0];
    uint32_t capacityAndStorage;
    union
    {
        int32_t* heapSlots;
        int32_t inlineSlots[2];
    };

    int32_t* slots()
    {
        if (capacityAndStorage & 0x80000000)
            return inlineSlots;
        return heapSlots;
    }
};

struct Context
{
    void* unk00;
    FlagArray* flags;
    uint8_t* mode;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

int8_t BGSInventoryInterface_GetQuickkeyIndex(void* global, void* object, int32_t value);
void BGSInventoryInterface_SetQuickkeyIndex(void* global, void* object, int32_t value, uint8_t mode);

int BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_2bdf1d2f(IntArray* self, Context* context)
{
    int32_t* it = self->begin();
    int32_t* end = self->end();
    for (; it != end; ++it)
    {
        int32_t value = *it;
        int8_t code = BGSInventoryInterface_GetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, context->unk00, value);
        if ((uint32_t)code <= 0xb)
        {
            context->flags->slots()[(uint32_t)code] = -1;
        }
        BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, context->unk00, value, *context->mode);
    }
    return 1;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_2bdf1d2f

// @f4 0x141273330
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_4304d6ca {
// The callback tested for each element; returns 1 when the element passes.
int FavoritesMenu_lambda_d420987b_operator_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_4304d6ca(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = FavoritesMenu_lambda_d420987b_operator_call(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_4304d6ca

// @f4 0x1412733a0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FavoritesMenu_lambda_91747953_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FavoritesMenu_lambda_91747953_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953

// @f4 0x141273410
namespace ns_BGSInventoryList_ForEach_lambda_91747953 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock); // lock
void BSReadWriteLock_UnlockRead(BSSpinLock* lock); // unlock

// Holds a spin lock until released.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    void Release()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSSpinLock* lock;
};

struct Item;

struct List
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(Item* item);
};

struct Owner
{
    void BGSInventoryList_ForEach_lambda_91747953(Item* item);

    uint8_t        unk00[0x58];
    List items; // 0x58
    uint8_t        unk59[0x1F];
    BSSpinLock     lock;  // 0x78
};

// Adds the item to the list under the lock.
void Owner::BGSInventoryList_ForEach_lambda_91747953(Item* item)
{
    Locker locker(&lock);
    items.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(item);
    locker.Release();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_91747953

// @f4 0x141273460
namespace ns_TESContainer_ForEachContainerObject_lambda_11cf885d {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FavoritesMenu_lambda_91747953_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FavoritesMenu_lambda_91747953_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_11cf885d(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_11cf885d

// @f4 0x1412734f0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_23b11a20 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void SaveFormID(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void ExpandBuffer(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// An object with bounds.  src: RTTI
class TESBoundObject : public TESForm {
};

// A hash table: objects to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        TESBoundObject* key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_23b11a203f5671713ffa829e00cdeabf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_23b11a20(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_23b11a203f5671713ffa829e00cdeabf_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(TESBoundObject*& key, uint32_t& count)
    {
        buffer->SaveFormID(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::BSTScatterTableBase_ForEachImpl_lambda_23b11a20<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_23b11a20

// @f4 0x1412735e0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructibleObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A recipe for crafting.  src: RTTI
class BGSConstructibleObject;

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void SaveFormID(TESForm* form, uint32_t flags);
};

// src: RTTI
class TESForm {
};

// src: RTTI
class BGSConstructibleObject : public TESForm {
};

// A hash table: a set of recipes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RecipeSet {
public:
    struct Entry {
        BGSConstructibleObject* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSConstructibleObject*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructibleObject(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9_: saves the form id of each recipe (its type has no name in C++).
struct SaveRecipes {
    void operator()(BGSConstructibleObject* recipe) const
    {
        buffer->SaveFormID(recipe, 0);
    }

    BGSSaveGameBuffer*& buffer;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSConstructibleObject* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void RecipeSet::BSTScatterTableBase_ForEachImpl_BGSConstructibleObject<SetForEachConstShimFunctor<SaveRecipes>>(SetForEachConstShimFunctor<SaveRecipes>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructibleObject

// @f4 0x141273710
namespace ns_PipboyInventoryData_ForEachItem_lambda_d420987b {
class Item;

class ItemVisitor
{
public:
    uint32_t FavoritesMenu_lambda_d420987b_operator_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem_lambda_d420987b(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem_lambda_d420987b(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FavoritesMenu_lambda_d420987b_operator_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace ns_PipboyInventoryData_ForEachItem_lambda_d420987b

// @f4 0x141273780
namespace ns_PipboyInventoryData_ForEachItem_lambda_eaef85d2 {
class Item;

class ItemVisitor
{
public:
    uint32_t FavoritesMenu_lambda_eaef85d2_operator_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem_lambda_eaef85d2(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem_lambda_eaef85d2(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FavoritesMenu_lambda_eaef85d2_operator_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace ns_PipboyInventoryData_ForEachItem_lambda_eaef85d2

// @f4 0x1412737f0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_298f7e05 {
extern "C" int FavoritesMenu_lambda_298f7e05_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_298f7e05(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FavoritesMenu_lambda_298f7e05_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_298f7e05

// @f4 0x141273860
namespace ns_BGSInventoryItem_ForEachStack_lambda_7ef4ad81 {
struct ListedForm
{
};

struct ListedFormNode
{
    char pad00[0x10];
    ListedFormNode* next;
    ListedForm* form;
};

struct ListedFormIndexSearch
{
    int* targetType;
    void* owner;
    uint16_t* index;
    bool* found;
};

struct ListedFormList
{
    void* vtbl;
    ListedFormNode* head;

    int VisitForType(ListedFormIndexSearch* search);
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
int8_t ExtraDataList_GetQuickkeyIndex(ListedForm* form);
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, void* owner, uint16_t index, uint8_t mode);

// src: reasoned name (walks the list until a form of the requested type is found)
int ListedFormList::VisitForType(ListedFormIndexSearch* search)
{
    int result = 1;
    ListedFormNode* node = head;
    while (result == 1 && node) {
        ListedForm* form = node->form;
        if (ExtraDataList_GetQuickkeyIndex(form) == *search->targetType) {
            BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, search->owner, *search->index, 0xfe);
            *search->found = true;
        }
        ++*search->index;
        node = node->next;
        result = *search->found == false;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_7ef4ad81

// @f4 0x1412738e0
namespace ns_BSTScatterTableKernel_GetAt_FavoritesMenu {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_FavoritesMenu(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_FavoritesMenu

// @f4 0x1412739b0
namespace ns_BSTScatterTableBase_KillTable_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSConstructibleObject_BSTSetKeyValuePolicy(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141273a70
namespace ns_BSTScatterTableBase_KillTable_FavoritesMenu {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_FavoritesMenu(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_FavoritesMenu

// @f4 0x141273b30
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSComponent {
// src: RTTI
class BGSComponent : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSComponent; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSComponent(Reader* reader, BGSComponent** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSComponent*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSComponent

// @f4 0x141273b90
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSConstructibleObject {
// src: RTTI
class BGSConstructibleObject : public TESForm
{
};

struct Reader
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* formID); // reads a form ID
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID); // looks a form up by ID

// Reads a form ID and resolves it to a constructible object; returns whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_BGSConstructibleObject(Reader* reader, BGSConstructibleObject** object)
{
    uint32_t formID = 0;
    bool result = reader->BGSLoadGameBuffer_LoadFormID(&formID);
    *object = dynamic_cast<BGSConstructibleObject*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSConstructibleObject

// @f4 0x141273bf0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructibleObject_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructibleObject_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x141273d20
namespace ns_BSTScatterTableKernel_SetAt_FavoritesMenu {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_FavoritesMenu(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_FavoritesMenu(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FavoritesMenu(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_FavoritesMenu

// @f4 0x141273e90
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x141273f20
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_FavoritesMenu(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_FavoritesMenu(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_FavoritesMenu(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_FavoritesMenu(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu

// @f4 0x141273fb0
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_ctor {
void BSTArrayBase_ctor(char*);
uint8_t BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_int_BSTSmallArrayHeapAllocator_48_ctor(char* arg0, uint32_t arg1, uint32_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x38));
    uint32_t value2 = arg1 > arg2 ? arg1 : arg2;
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    out1.f8 = arg0;
    uint8_t result3 = BSTArrayBase_InitialReserve((arg0 + 0x38), &out1, value2, 4);
    if (result3 != 0) {
        if (arg2 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = arg2;
        }
    }
    return arg0;
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_ctor

// @f4 0x141274040
namespace ns_BSTArray_ctor_FavoriteMgr_Events {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_FavoriteMgr_Events(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_FavoriteMgr_Events

// @f4 0x1412740c0
namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412740C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412740C0();
};

// Starts unlocked with empty lists.
LockedLists1412740C0::LockedLists1412740C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_ctor

// @f4 0x141274360
namespace ns_BSTSmallArray_int_12_ctor {
void BSTArray_int_BSTSmallArrayHeapAllocator_48_ctor(void* apThis);

void* BSTSmallArray_int_12_ctor(void* apThis)
{
	BSTArray_int_BSTSmallArrayHeapAllocator_48_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_int_12_ctor

// @f4 0x141274390
namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the FavoritesMenu creator with the UI, creating the UI on first use.  src: STRING "FavoritesMenu"
Registration* TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "FavoritesMenu", TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_ctor

// @f4 0x141274420
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_dtor {
// BSTArray_int_BSTSmallArrayHeapAllocator_48_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_int_BSTSmallArrayHeapAllocator_48_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 38
};

void SmallArray::BSTArray_int_BSTSmallArrayHeapAllocator_48_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_dtor

// @f4 0x141274460
namespace ns_BSTArray_dtor_FavoriteMgr_Events {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_FavoriteMgr_Events();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::BSTArray_dtor_FavoriteMgr_Events()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_FavoriteMgr_Events

// @f4 0x1412744f0
namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_dtor

// @f4 0x1412745d0
namespace ns_BSTScatterTableBase_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141274690
namespace ns_BSTScatterTableBase_dtor_FavoritesMenu {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_FavoritesMenu(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_FavoritesMenu(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_FavoritesMenu(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_FavoritesMenu

// @f4 0x141274820
namespace ns_BSTSmallArray_int_12_dtor {
// BSTSmallArray_int_12_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_int_12_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 38
};

void SmallArray::BSTSmallArray_int_12_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_int_12_dtor

// @f4 0x141274980
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_1cbf6be0_operator_call {
void BGSSaveGameBuffer_SaveFormID_TESForm(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_1cbf6be0_operator_call(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    char* v4 = *reinterpret_cast<char**>(v3);
    BGSSaveGameBuffer_SaveFormID_TESForm(v4, v2, 0);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_1cbf6be0_operator_call

// @f4 0x141274a00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141274a50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FavoritesMenu {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_FavoritesMenu(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FavoritesMenu

// @f4 0x141274aa0
namespace ns_FavoritesManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FavoritesManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FavoritesManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FavoritesManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FavoritesManager_scalar_deleting_dtor

// @f4 0x141274b00
namespace ns_FavoritesMenu_scalar_deleting_dtor {
extern "C" void FavoritesMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FavoritesMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::FavoritesMenu_scalar_deleting_dtor(unsigned int flag)
{
    FavoritesMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_FavoritesMenu_scalar_deleting_dtor

// @f4 0x141274b50
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructibleObject_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSConstructibleObject_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141274ba0
namespace ns_BSTScatterTableHeapAllocator_Allocate_FavoritesMenu {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_FavoritesMenu(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_FavoritesMenu

// @f4 0x141274c70
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_Clear {
struct InlineBufferString
{
    uint32_t sizeAndFlags;
    uint32_t pad04;
    char* heapData;
    char padding10[0x28];
    uint32_t length;

    const char* GetData() const { return (sizeAndFlags & 0x80000000) ? reinterpret_cast<const char*>(&heapData) : heapData; }
    void Clear(bool release);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineBufferString* str);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void InlineBufferString::Clear(bool release)
{
    if (GetData()) {
        if (release)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        length = 0;
    }
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_Clear

// @f4 0x141274cb0
namespace ns_BSTArray_Clear_FavoriteMgr_Events {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FavoriteMgr_Events

// @f4 0x141274e10
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructibleObject_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructibleObject_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141274e50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_FavoritesMenu {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_FavoritesMenu(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_FavoritesMenu

// @f4 0x141274f80
namespace ns_BSTScatterTableKernel_GetAt_FavoritesMenu_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_FavoritesMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_FavoritesMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_FavoritesMenu_2

// @f4 0x141274fe0
namespace ns_BSTScatterTableBase_GetAtImpl_BGSConstructibleObject_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *key, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141275070
namespace ns_BSTScatterTableBase_GetAtImpl_FavoritesMenu {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_FavoritesMenu(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_FavoritesMenu

// @f4 0x141275110
namespace ns_BSTSetBase_GetIsElement_BGSConstructibleObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BGSConstructibleObject

// @f4 0x1412751a0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructibleObject_BSTSetKeyValuePolicy(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x1412751f0
namespace ns_BSTScatterTableKernel_GetNewEntry_FavoritesMenu {
// BSTScatterTableEntry<TESBoundObject*, uint>: one slot of the hash table.
struct TESBoundObjectUintEntry {
    void* key;
    uint32_t value;
    TESBoundObjectUintEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values uint: the counts of a hash table.
struct TESBoundObjectUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectUintEntry* GetNewEntry(TESBoundObjectUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectUintEntry* TESBoundObjectUintEntryKernel::GetNewEntry(TESBoundObjectUintEntry* entries)
{
    TESBoundObjectUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_FavoritesMenu

// @f4 0x141275290
namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_FavoritesMenu {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_FavoritesMenu(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_FavoritesMenu

// @f4 0x141275350
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x38), callback, count, 0x4);
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_InitialReserve

// @f4 0x141275390
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_InitialSetup

// @f4 0x141275430
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141275440
namespace ns_BSTScatterTableKernel_NoOpFunctor_FavoritesMenu {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_FavoritesMenu()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_FavoritesMenu

// @f4 0x141275450
namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_Notify

// @f4 0x141275790
namespace ns_UserEvents_QQuickkey10 {
extern int UserEvents_QQuickkey10_local_static_guard;
extern unsigned char UserEvents_QQuickkey10_Quickkey10Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey10_Quickkey10Str();

void* UserEvents_QQuickkey10()
{
    if ((UserEvents_QQuickkey10_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey10_local_static_guard = UserEvents_QQuickkey10_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey10_Quickkey10Str, "Quickkey10");
        atexit_atonexit(atexit_UserEvents_QQuickkey10_Quickkey10Str);
    }
    return UserEvents_QQuickkey10_Quickkey10Str;
}
}   // namespace ns_UserEvents_QQuickkey10

// @f4 0x1412757f0
namespace ns_UserEvents_QQuickkey11 {
extern int UserEvents_QQuickkey11_local_static_guard;
extern unsigned char UserEvents_QQuickkey11_Quickkey11Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey11_Quickkey11Str();

void* UserEvents_QQuickkey11()
{
    if ((UserEvents_QQuickkey11_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey11_local_static_guard = UserEvents_QQuickkey11_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey11_Quickkey11Str, "Quickkey11");
        atexit_atonexit(atexit_UserEvents_QQuickkey11_Quickkey11Str);
    }
    return UserEvents_QQuickkey11_Quickkey11Str;
}
}   // namespace ns_UserEvents_QQuickkey11

// @f4 0x141275850
namespace ns_UserEvents_QQuickkey12 {
// The quick-key manager is held in static storage; the companion word records whether it
// has been set up (bit 0). The name hint comes from the "Quickkey12" literal passed at init.
struct QuickKeyStorage {
    void BSFixedString_ctor_char(const char* name);
    void* vftable;
};
extern QuickKeyStorage UserEvents_QQuickkey12_Quickkey12Str;
extern uint32_t UserEvents_QQuickkey12_local_static_guard;
extern void* atexit_UserEvents_QQuickkey12_Quickkey12Str;
void atexit_atonexit(void* target);

// Returns the shared manager, creating and registering it on first use.
QuickKeyStorage* UserEvents_QQuickkey12()
{
    uint32_t state = UserEvents_QQuickkey12_local_static_guard;
    if (!(state & 1))
    {
        UserEvents_QQuickkey12_local_static_guard = state | 1;
        QuickKeyStorage* storage = &UserEvents_QQuickkey12_Quickkey12Str;
        storage->BSFixedString_ctor_char("Quickkey12");
        atexit_atonexit(&atexit_UserEvents_QQuickkey12_Quickkey12Str);
    }
    return &UserEvents_QQuickkey12_Quickkey12Str;
}
}   // namespace ns_UserEvents_QQuickkey12

// @f4 0x1412758b0
namespace ns_UserEvents_QQuickkey1 {
extern int UserEvents_QQuickkey1_local_static_guard;
extern unsigned char UserEvents_QQuickkey1_Quickkey1Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey1_Quickkey1Str();

void* UserEvents_QQuickkey1()
{
    if ((UserEvents_QQuickkey1_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey1_local_static_guard = UserEvents_QQuickkey1_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey1_Quickkey1Str, "Quickkey1");
        atexit_atonexit(atexit_UserEvents_QQuickkey1_Quickkey1Str);
    }
    return UserEvents_QQuickkey1_Quickkey1Str;
}
}   // namespace ns_UserEvents_QQuickkey1

// @f4 0x141275910
namespace ns_UserEvents_QQuickkey2 {
extern int UserEvents_QQuickkey2_local_static_guard;
extern unsigned char UserEvents_QQuickkey2_Quickkey2Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey2_Quickkey2Str();

void* UserEvents_QQuickkey2()
{
    if ((UserEvents_QQuickkey2_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey2_local_static_guard = UserEvents_QQuickkey2_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey2_Quickkey2Str, "Quickkey2");
        atexit_atonexit(atexit_UserEvents_QQuickkey2_Quickkey2Str);
    }
    return UserEvents_QQuickkey2_Quickkey2Str;
}
}   // namespace ns_UserEvents_QQuickkey2

// @f4 0x141275970
namespace ns_UserEvents_QQuickkey3 {
extern int UserEvents_QQuickkey3_local_static_guard;
extern unsigned char UserEvents_QQuickkey3_Quickkey3Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey3_Quickkey3Str();

void* UserEvents_QQuickkey3()
{
    if ((UserEvents_QQuickkey3_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey3_local_static_guard = UserEvents_QQuickkey3_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey3_Quickkey3Str, "Quickkey3");
        atexit_atonexit(atexit_UserEvents_QQuickkey3_Quickkey3Str);
    }
    return UserEvents_QQuickkey3_Quickkey3Str;
}
}   // namespace ns_UserEvents_QQuickkey3

// @f4 0x1412759d0
namespace ns_UserEvents_QQuickkey4 {
extern int UserEvents_QQuickkey4_local_static_guard;
extern unsigned char UserEvents_QQuickkey4_Quickkey4Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey4_Quickkey4Str();

void* UserEvents_QQuickkey4()
{
    if ((UserEvents_QQuickkey4_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey4_local_static_guard = UserEvents_QQuickkey4_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey4_Quickkey4Str, "Quickkey4");
        atexit_atonexit(atexit_UserEvents_QQuickkey4_Quickkey4Str);
    }
    return UserEvents_QQuickkey4_Quickkey4Str;
}
}   // namespace ns_UserEvents_QQuickkey4

// @f4 0x141275a30
namespace ns_UserEvents_QQuickkey5 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t UserEvents_QQuickkey5_local_static_guard;
extern FixedString UserEvents_QQuickkey5_Quickkey5Str;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_UserEvents_QQuickkey5_Quickkey5Str();

// The "Quickkey5" control name, built on first use and released at exit.
const FixedString* UserEvents_QQuickkey5()
{
    if (!(UserEvents_QQuickkey5_local_static_guard & 1))
    {
        UserEvents_QQuickkey5_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QQuickkey5_Quickkey5Str, "Quickkey5");
        atexit_atonexit(atexit_UserEvents_QQuickkey5_Quickkey5Str);
    }
    return &UserEvents_QQuickkey5_Quickkey5Str;
}
}   // namespace ns_UserEvents_QQuickkey5

// @f4 0x141275a90
namespace ns_UserEvents_QQuickkey6 {
extern int UserEvents_QQuickkey6_local_static_guard;
extern unsigned char UserEvents_QQuickkey6_Quickkey6Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey6_Quickkey6Str();

void* UserEvents_QQuickkey6()
{
    if ((UserEvents_QQuickkey6_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey6_local_static_guard = UserEvents_QQuickkey6_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey6_Quickkey6Str, "Quickkey6");
        atexit_atonexit(atexit_UserEvents_QQuickkey6_Quickkey6Str);
    }
    return UserEvents_QQuickkey6_Quickkey6Str;
}
}   // namespace ns_UserEvents_QQuickkey6

// @f4 0x141275af0
namespace ns_UserEvents_QQuickkey7 {
extern int UserEvents_QQuickkey7_local_static_guard;
extern unsigned char UserEvents_QQuickkey7_Quickkey7Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey7_Quickkey7Str();

void* UserEvents_QQuickkey7()
{
    if ((UserEvents_QQuickkey7_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey7_local_static_guard = UserEvents_QQuickkey7_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey7_Quickkey7Str, "Quickkey7");
        atexit_atonexit(atexit_UserEvents_QQuickkey7_Quickkey7Str);
    }
    return UserEvents_QQuickkey7_Quickkey7Str;
}
}   // namespace ns_UserEvents_QQuickkey7

// @f4 0x141275b50
namespace ns_UserEvents_QQuickkey8 {
extern char UserEvents_QQuickkey8_Quickkey8Str;
extern uint32_t UserEvents_QQuickkey8_local_static_guard;
extern char atexit_UserEvents_QQuickkey8_Quickkey8Str;
extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);

void* UserEvents_QQuickkey8()
{
    uint32_t fl = UserEvents_QQuickkey8_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        UserEvents_QQuickkey8_local_static_guard = fl;
        BSFixedString_ctor_char(&UserEvents_QQuickkey8_Quickkey8Str, "Quickkey8");
        atexit_atonexit(&atexit_UserEvents_QQuickkey8_Quickkey8Str);
    }
    return &UserEvents_QQuickkey8_Quickkey8Str;
}
}   // namespace ns_UserEvents_QQuickkey8

// @f4 0x141275bb0
namespace ns_UserEvents_QQuickkey9 {
extern int UserEvents_QQuickkey9_local_static_guard;
extern unsigned char UserEvents_QQuickkey9_Quickkey9Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkey9_Quickkey9Str();

void* UserEvents_QQuickkey9()
{
    if ((UserEvents_QQuickkey9_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkey9_local_static_guard = UserEvents_QQuickkey9_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkey9_Quickkey9Str, "Quickkey9");
        atexit_atonexit(atexit_UserEvents_QQuickkey9_Quickkey9Str);
    }
    return UserEvents_QQuickkey9_Quickkey9Str;
}
}   // namespace ns_UserEvents_QQuickkey9

// @f4 0x141275c10
namespace ns_UserEvents_QQuickkeyDown {
extern int UserEvents_QQuickkeyDown_local_static_guard;
extern unsigned char UserEvents_QQuickkeyDown_QuickkeyDownStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkeyDown_QuickkeyDownStr();

void* UserEvents_QQuickkeyDown()
{
    if ((UserEvents_QQuickkeyDown_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkeyDown_local_static_guard = UserEvents_QQuickkeyDown_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkeyDown_QuickkeyDownStr, "QuickkeyDown");
        atexit_atonexit(atexit_UserEvents_QQuickkeyDown_QuickkeyDownStr);
    }
    return UserEvents_QQuickkeyDown_QuickkeyDownStr;
}
}   // namespace ns_UserEvents_QQuickkeyDown

// @f4 0x141275c70
namespace ns_UserEvents_QQuickkeyLeft {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t UserEvents_QQuickkeyLeft_local_static_guard;
extern FixedString UserEvents_QQuickkeyLeft_QuickkeyLeftStr;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_UserEvents_QQuickkeyLeft_QuickkeyLeftStr();

// The "QuickkeyLeft" control name, built on first use and released at exit.
const FixedString* UserEvents_QQuickkeyLeft()
{
    if (!(UserEvents_QQuickkeyLeft_local_static_guard & 1))
    {
        UserEvents_QQuickkeyLeft_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QQuickkeyLeft_QuickkeyLeftStr, "QuickkeyLeft");
        atexit_atonexit(atexit_UserEvents_QQuickkeyLeft_QuickkeyLeftStr);
    }
    return &UserEvents_QQuickkeyLeft_QuickkeyLeftStr;
}
}   // namespace ns_UserEvents_QQuickkeyLeft

// @f4 0x141275cd0
namespace ns_UserEvents_QQuickkeyRight {
extern int UserEvents_QQuickkeyRight_local_static_guard;
extern unsigned char UserEvents_QQuickkeyRight_QuickkeyRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkeyRight_QuickkeyRightStr();

void* UserEvents_QQuickkeyRight()
{
    if ((UserEvents_QQuickkeyRight_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkeyRight_local_static_guard = UserEvents_QQuickkeyRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkeyRight_QuickkeyRightStr, "QuickkeyRight");
        atexit_atonexit(atexit_UserEvents_QQuickkeyRight_QuickkeyRightStr);
    }
    return UserEvents_QQuickkeyRight_QuickkeyRightStr;
}
}   // namespace ns_UserEvents_QQuickkeyRight

// @f4 0x141275d30
namespace ns_UserEvents_QQuickkeyUp {
extern int UserEvents_QQuickkeyUp_local_static_guard;
extern unsigned char UserEvents_QQuickkeyUp_QuickkeyUpStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkeyUp_QuickkeyUpStr();

void* UserEvents_QQuickkeyUp()
{
    if ((UserEvents_QQuickkeyUp_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkeyUp_local_static_guard = UserEvents_QQuickkeyUp_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkeyUp_QuickkeyUpStr, "QuickkeyUp");
        atexit_atonexit(atexit_UserEvents_QQuickkeyUp_QuickkeyUpStr);
    }
    return UserEvents_QQuickkeyUp_QuickkeyUpStr;
}
}   // namespace ns_UserEvents_QQuickkeyUp

// @f4 0x141275d90
namespace ns_UserEvents_QQuickkeys {
extern int UserEvents_QQuickkeys_local_static_guard;
extern unsigned char UserEvents_QQuickkeys_QuickkeysStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickkeys_QuickkeysStr();

void* UserEvents_QQuickkeys()
{
    if ((UserEvents_QQuickkeys_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickkeys_local_static_guard = UserEvents_QQuickkeys_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickkeys_QuickkeysStr, "Quickkeys");
        atexit_atonexit(atexit_UserEvents_QQuickkeys_QuickkeysStr);
    }
    return UserEvents_QQuickkeys_QuickkeysStr;
}
}   // namespace ns_UserEvents_QQuickkeys

// @f4 0x141275e70
namespace ns_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141275f80
namespace ns_BSTScatterTableBase_Rehash_FavoritesMenu {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_FavoritesMenu_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_FavoritesMenu(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_FavoritesMenu_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_FavoritesMenu

// @f4 0x141276090
namespace ns_BSTHashMapBase_Remove_TESBoundObject_uint {
struct UnkTable_141276090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276090
{
    uint64_t unk00;
    UnkTable_141276090 table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(UnkTable_141276090* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESBoundObject_uint(UnkOwner_141276090* owner, uint64_t* key)
{
    UnkTable_141276090* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESBoundObject_uint

// @f4 0x1412760e0
namespace ns_BSTScatterTableKernel_Remove_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSConstructibleObject_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x141276100
namespace ns_BSTScatterTableKernel_Remove_TESBoundObject_BSTScatterTableDefaultKVStorage {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESBoundObject_BSTScatterTableDefaultKVStorage(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESBoundObject_BSTScatterTableDefaultKVStorage

// @f4 0x141276120
namespace ns_BSTSetBase_RemoveElement_BGSConstructibleObject {
struct UnkTable_141276120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276120
{
    uint64_t unk00;
    UnkTable_141276120 table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(UnkTable_141276120* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BGSConstructibleObject(UnkOwner_141276120* owner, uint64_t* key)
{
    UnkTable_141276120* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BGSConstructibleObject

// @f4 0x141276170
namespace ns_BSTScatterTableBase_RemoveImpl_BGSConstructibleObject_BSTSetKeyValuePolicy {
struct HashMap_141276170
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(HashMap_141276170* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSConstructibleObject_BSTSetKeyValuePolicy(HashMap_141276170* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSConstructibleObject_BSTSetKeyValuePolicy(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSConstructibleObject_BSTSetKeyValuePolicy

// @f4 0x1412761c0
namespace ns_BSTScatterTableBase_RemoveImpl_TESBoundObject_uint {
struct HashMap_1412761c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(HashMap_1412761c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESBoundObject(HashMap_1412761c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESBoundObject_AlwaysMatchFunctor(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESBoundObject_uint

// @f4 0x141276220
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1412763c0
namespace ns_BSTScatterTableKernel_SetAt_FavoritesMenu_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_FavoritesMenu(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_FavoritesMenu_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FavoritesMenu(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_FavoritesMenu_2

// @f4 0x141276510
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSConstructibleObject {
struct HashMap_141276510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap_141276510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(HashMap_141276510* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSConstructibleObject(HashMap_141276510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructibleObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSConstructibleObject_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSConstructibleObject

// @f4 0x1412765a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu_2 {
struct HashMap_1412765a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_FavoritesMenu(HashMap_1412765a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_FavoritesMenu(HashMap_1412765a0* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu_2(HashMap_1412765a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_FavoritesMenu(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_FavoritesMenu(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_FavoritesMenu_2

// @f4 0x141276630
namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_SetSize {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<int, BSTSmallArrayHeapAllocator<48>>
struct IntArraySmall48 : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArraySmall48::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(int) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(int) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_int_BSTSmallArrayHeapAllocator_48_SetSize

// @f4 0x142ac8a90
namespace ns_init_DEG_15_FavoritesMenu {
extern float DEG_1_FavoritesMenu;
extern float real_41700000;
extern float DEG_15_FavoritesMenu;

void init_DEG_15_FavoritesMenu()
{
	DEG_15_FavoritesMenu = real_41700000 * DEG_1_FavoritesMenu;
}
}   // namespace ns_init_DEG_15_FavoritesMenu

// @f4 0x142ac8ab0
namespace ns_init_DEG_1_FavoritesMenu {
extern float DEG_TO_RAD_FavoritesMenu;
extern float DEG_1_FavoritesMenu;

void init_DEG_1_FavoritesMenu()
{
    DEG_1_FavoritesMenu = DEG_TO_RAD_FavoritesMenu;
}
}   // namespace ns_init_DEG_1_FavoritesMenu

// @f4 0x142ac8ad0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FavoritesMenu {
extern unsigned char EmptyIdentifierSC_FavoritesMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FavoritesMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FavoritesMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FavoritesMenu

// @f4 0x142ac8ae0
namespace ns_init_bhkConvert_fBS2HkScaleSC_FavoritesMenu {
extern float fHk2BSScaleSC_FavoritesMenu;
extern float fBS2HkScaleSC_FavoritesMenu;

float init_bhkConvert_fBS2HkScaleSC_FavoritesMenu()
{
    fBS2HkScaleSC_FavoritesMenu = 1.0f / fHk2BSScaleSC_FavoritesMenu;
    return 1.0f / fHk2BSScaleSC_FavoritesMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FavoritesMenu

// @f4 0x142ac8b00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FavoritesMenu {
extern float DEG_15_FavoritesMenu;
extern float fMaxAngleToConsiderForwardC_FavoritesMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FavoritesMenu()
{
    fMaxAngleToConsiderForwardC_FavoritesMenu = DEG_15_FavoritesMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FavoritesMenu

// @f4 0x142ac8b20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FavoritesMenu {
extern float DEG_15_FavoritesMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_FavoritesMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FavoritesMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_FavoritesMenu = DEG_15_FavoritesMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FavoritesMenu

// @f4 0x142ac8b40
namespace ns_init_Movement_Constants_fSmallAngleS_FavoritesMenu {
extern float DEG_1_FavoritesMenu;
extern float fSmallAngleS_FavoritesMenu;

void init_Movement_Constants_fSmallAngleS_FavoritesMenu()
{
    fSmallAngleS_FavoritesMenu = DEG_1_FavoritesMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FavoritesMenu

// @f4 0x142ac8b60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FavoritesMenu {
extern float DEG_1_FavoritesMenu;
extern float fSmallAngleSpeedS_FavoritesMenu;

void init_Movement_Constants_fSmallAngleSpeedS_FavoritesMenu()
{
    fSmallAngleSpeedS_FavoritesMenu = DEG_1_FavoritesMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FavoritesMenu

// @f4 0x142ac8b80
namespace ns_init_g_FavoritesMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu();

uint64_t init_g_FavoritesMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "FavoritesMenu", (void*)&TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_FavoritesMenuFactory

// @f4 0x142ac8bc0
namespace ns_init_spInputLayer_FavoritesMenu {
void atexit_spInputLayer_FavoritesMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInputLayer_FavoritesMenu()
{
    atexit_atonexit(atexit_spInputLayer_FavoritesMenu);
}
}   // namespace ns_init_spInputLayer_FavoritesMenu

// @f4 0x142ac8bd0
namespace ns_init_bhkConvert_vBS2HkScaleSC_FavoritesMenu {
extern float fBS2HkScaleSC_FavoritesMenu;
extern float vBS2HkScaleSC_FavoritesMenu;
extern float vBS2HkScaleSC_m128_f32_1_FavoritesMenu;
extern float vBS2HkScaleSC_m128_f32_2_FavoritesMenu;

void init_bhkConvert_vBS2HkScaleSC_FavoritesMenu()
{
	vBS2HkScaleSC_FavoritesMenu = fBS2HkScaleSC_FavoritesMenu;
	vBS2HkScaleSC_m128_f32_1_FavoritesMenu = fBS2HkScaleSC_FavoritesMenu;
	vBS2HkScaleSC_m128_f32_2_FavoritesMenu = fBS2HkScaleSC_FavoritesMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FavoritesMenu

// @f4 0x142ac8c00
namespace ns_init_bhkConvert_vHk2BSScaleSC_FavoritesMenu {
extern float fHk2BSScaleSC_FavoritesMenu;
extern float vHk2BSScaleSC_FavoritesMenu;
extern float vHk2BSScaleSC_m128_f32_1_FavoritesMenu;
extern float vHk2BSScaleSC_m128_f32_2_FavoritesMenu;

void init_bhkConvert_vHk2BSScaleSC_FavoritesMenu()
{
	vHk2BSScaleSC_FavoritesMenu = fHk2BSScaleSC_FavoritesMenu;
	vHk2BSScaleSC_m128_f32_1_FavoritesMenu = fHk2BSScaleSC_FavoritesMenu;
	vHk2BSScaleSC_m128_f32_2_FavoritesMenu = fHk2BSScaleSC_FavoritesMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FavoritesMenu

// @f4 0x142bf1850
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FavoritesMenu {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FavoritesMenu

// @f4 0x142bf18f0
namespace ns_atexit_UserEvents_QQuickkey10_Quickkey10Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey10_Quickkey10Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey10_Quickkey10Str() { BSFixedString_dtor(&UserEvents_QQuickkey10_Quickkey10Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey10_Quickkey10Str

// @f4 0x142bf1900
namespace ns_atexit_UserEvents_QQuickkey11_Quickkey11Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey11_Quickkey11Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey11_Quickkey11Str() { BSFixedString_dtor(&UserEvents_QQuickkey11_Quickkey11Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey11_Quickkey11Str

// @f4 0x142bf1910
namespace ns_atexit_UserEvents_QQuickkey12_Quickkey12Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey12_Quickkey12Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey12_Quickkey12Str() { BSFixedString_dtor(&UserEvents_QQuickkey12_Quickkey12Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey12_Quickkey12Str

// @f4 0x142bf1920
namespace ns_atexit_UserEvents_QQuickkey1_Quickkey1Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey1_Quickkey1Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey1_Quickkey1Str() { BSFixedString_dtor(&UserEvents_QQuickkey1_Quickkey1Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey1_Quickkey1Str

// @f4 0x142bf1930
namespace ns_atexit_UserEvents_QQuickkey2_Quickkey2Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey2_Quickkey2Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey2_Quickkey2Str() { BSFixedString_dtor(&UserEvents_QQuickkey2_Quickkey2Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey2_Quickkey2Str

// @f4 0x142bf1940
namespace ns_atexit_UserEvents_QQuickkey3_Quickkey3Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey3_Quickkey3Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey3_Quickkey3Str() { BSFixedString_dtor(&UserEvents_QQuickkey3_Quickkey3Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey3_Quickkey3Str

// @f4 0x142bf1950
namespace ns_atexit_UserEvents_QQuickkey4_Quickkey4Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey4_Quickkey4Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey4_Quickkey4Str() { BSFixedString_dtor(&UserEvents_QQuickkey4_Quickkey4Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey4_Quickkey4Str

// @f4 0x142bf1960
namespace ns_atexit_UserEvents_QQuickkey5_Quickkey5Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey5_Quickkey5Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey5_Quickkey5Str() { BSFixedString_dtor(&UserEvents_QQuickkey5_Quickkey5Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey5_Quickkey5Str

// @f4 0x142bf1970
namespace ns_atexit_UserEvents_QQuickkey6_Quickkey6Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey6_Quickkey6Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey6_Quickkey6Str() { BSFixedString_dtor(&UserEvents_QQuickkey6_Quickkey6Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey6_Quickkey6Str

// @f4 0x142bf1980
namespace ns_atexit_UserEvents_QQuickkey7_Quickkey7Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey7_Quickkey7Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey7_Quickkey7Str() { BSFixedString_dtor(&UserEvents_QQuickkey7_Quickkey7Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey7_Quickkey7Str

// @f4 0x142bf1990
namespace ns_atexit_UserEvents_QQuickkey8_Quickkey8Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey8_Quickkey8Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey8_Quickkey8Str() { BSFixedString_dtor(&UserEvents_QQuickkey8_Quickkey8Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey8_Quickkey8Str

// @f4 0x142bf19a0
namespace ns_atexit_UserEvents_QQuickkey9_Quickkey9Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkey9_Quickkey9Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkey9_Quickkey9Str() { BSFixedString_dtor(&UserEvents_QQuickkey9_Quickkey9Str); }
}   // namespace ns_atexit_UserEvents_QQuickkey9_Quickkey9Str

// @f4 0x142bf19b0
namespace ns_atexit_UserEvents_QQuickkeyDown_QuickkeyDownStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkeyDown_QuickkeyDownStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkeyDown_QuickkeyDownStr() { BSFixedString_dtor(&UserEvents_QQuickkeyDown_QuickkeyDownStr); }
}   // namespace ns_atexit_UserEvents_QQuickkeyDown_QuickkeyDownStr

// @f4 0x142bf19c0
namespace ns_atexit_UserEvents_QQuickkeyLeft_QuickkeyLeftStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkeyLeft_QuickkeyLeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkeyLeft_QuickkeyLeftStr() { BSFixedString_dtor(&UserEvents_QQuickkeyLeft_QuickkeyLeftStr); }
}   // namespace ns_atexit_UserEvents_QQuickkeyLeft_QuickkeyLeftStr

// @f4 0x142bf19d0
namespace ns_atexit_UserEvents_QQuickkeyRight_QuickkeyRightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkeyRight_QuickkeyRightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkeyRight_QuickkeyRightStr() { BSFixedString_dtor(&UserEvents_QQuickkeyRight_QuickkeyRightStr); }
}   // namespace ns_atexit_UserEvents_QQuickkeyRight_QuickkeyRightStr

// @f4 0x142bf19e0
namespace ns_atexit_UserEvents_QQuickkeyUp_QuickkeyUpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkeyUp_QuickkeyUpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkeyUp_QuickkeyUpStr() { BSFixedString_dtor(&UserEvents_QQuickkeyUp_QuickkeyUpStr); }
}   // namespace ns_atexit_UserEvents_QQuickkeyUp_QuickkeyUpStr

// @f4 0x142bf19f0
namespace ns_atexit_UserEvents_QQuickkeys_QuickkeysStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickkeys_QuickkeysStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickkeys_QuickkeysStr() { BSFixedString_dtor(&UserEvents_QQuickkeys_QuickkeysStr); }
}   // namespace ns_atexit_UserEvents_QQuickkeys_QuickkeysStr

// @f4 0x142bf1a00
namespace ns_atexit_spInputLayer_FavoritesMenu {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* spInputLayer_3;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void atexit_spInputLayer_FavoritesMenu()
{
    void* value = spInputLayer_3;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
}
}   // namespace ns_atexit_spInputLayer_FavoritesMenu
