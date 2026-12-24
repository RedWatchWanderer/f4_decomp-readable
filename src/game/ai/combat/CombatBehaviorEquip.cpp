// Functions of game/ai/combat/CombatBehaviorEquip in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141105e40
namespace ns_CombatBehaviorEquip_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorEquip_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatBehaviorEquip_lambda_3763db3e_ctor

// @f4 0x141105e60
namespace ns_CombatBehaviorEquip_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorEquip_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorEquip_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorEquip_lambda_3763db3e_operator_call

// @f4 0x141105ea0
namespace ns_CombatBehaviorEquip_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorEquip_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_CombatBehaviorEquip_lambda_3917b636_ctor

// @f4 0x141105eb0
namespace ns_CombatBehaviorEquip_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorEquip_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_3917b636_operator_call

// @f4 0x141105f00
namespace ns_CombatBehaviorEquip_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorEquip_lambda_4b841932_operator_call

// @f4 0x141105f50
namespace ns_CombatBehaviorEquipContext_ctor_uint {
class CombatFormObject {
public:
    virtual ~CombatFormObject();
    virtual void DeleteThis();
    volatile long m_refCount;
    void IncRefCount(){_InterlockedIncrement(&m_refCount);}
    void DecRefCount(){if(_InterlockedDecrement(&m_refCount)==0)DeleteThis();}
};
class CombatInventoryItem:public CombatFormObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer():ptr(0) {}
    NiPointer& operator=(T* value) {
        T* old=ptr;
        if(old!=value){if(value)value->IncRefCount();ptr=value;if(old)old->DecRefCount();}
        return *this;
    }
};
class CombatEquipment {public:CombatInventoryItem* GetItem(unsigned short slots) const;};
class CombatInventory {
public:
    unsigned char reserved[352];
    CombatEquipment CurrentEquipment;
};
class CombatController {
public:
    unsigned char reserved[80];
    CombatInventory* pCombatInventory;
};
class CombatBehaviorThread;
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
class CombatBehaviorController {
public:
    unsigned char reserved[48];
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char reserved[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
class CombatBehaviorEquipContext:public CombatBehaviorContext<CombatBehaviorEquipContext> {
public:
    unsigned int uiSlot;
    NiPointer<CombatInventoryItem> spItem;
    bool bEquipped;
    CombatBehaviorEquipContext(unsigned int slot);
};
// src: PC_PDB_2019 0x141105f50
CombatBehaviorEquipContext::CombatBehaviorEquipContext(unsigned int slot):uiSlot(slot),bEquipped(false) {
    CombatInventory* inventory=CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory;
    unsigned short mask=1;
    mask=static_cast<unsigned short>(mask<<uiSlot);
    spItem=inventory->CurrentEquipment.GetItem(mask);
}

}   // namespace ns_CombatBehaviorEquipContext_ctor_uint

// @f4 0x141105ff0
namespace ns_CombatBehaviorEquipContext_CheckEquipmentChanged {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long refCount;
};

class CombatInventoryItemPtr {
public:
    CombatInventoryItemPtr& operator=(CombatInventoryItem* p) throw()
    {
        CombatInventoryItem* old = object;
        if (old != p) {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    CombatInventoryItem* object;
};

class CombatEquipment {
public:
    CombatInventoryItem* GetItem(uint16_t slotMask) const;
};

class CombatInventory {
public:
    bool CanEquip(uint32_t slot, CombatInventoryItem* item);
    bool IsItemEquipped(CombatInventoryItem* item) const;

    char pad000[0x160];
    CombatEquipment equipment;      // 0x160
};

struct CombatController {
    char pad000[0x50];
    CombatInventory* inventory;     // 0x50
};

struct CombatObj68 {
    char pad000[0x68];
    CombatController* controller; // 0x68
};

struct CombatActor {
    char pad000[0x158];
    CombatObj68* obj;     // 0x158
};

struct ThreadData {
    char pad000[0x8f0];
    CombatActor* actor;   // 0x8f0
};

extern __declspec(thread) CombatActor* CombatBehaviorController_pCurrentThread;

class CombatBehaviorEquipContext {
public:
    bool CheckEquipmentChanged();

    uint32_t uiSlot;                // 0x00
    CombatInventoryItemPtr spItem;  // 0x08
    bool bEquipped;                 // 0x10
};

// src: PC_PDB_2019 0x141105ff0
bool CombatBehaviorEquipContext::CheckEquipmentChanged()
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->obj->controller->inventory;
    CombatInventoryItem* item = inventory->equipment.GetItem((uint16_t)(1 << uiSlot));
    if (item == spItem.object || !inventory->CanEquip(uiSlot, item)) {
        if (!bEquipped || !spItem.object || inventory->IsItemEquipped(spItem.object))
            return false;
    }
    spItem = item;
    bEquipped = false;
    return true;
}
}   // namespace ns_CombatBehaviorEquipContext_CheckEquipmentChanged

// @f4 0x1411060e0
namespace ns_CombatBehaviorEquipContext_CanEquipItem {
class CombatInventoryItem;
class CombatInventory
{
public:
    bool CanEquip(unsigned int slot, CombatInventoryItem* item);
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    CombatInventory* inventory;         // 0x50
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorEquipContext
{
public:
    bool CanEquipItem() const;

    unsigned int slot;                  // 0x00
    CombatInventoryItem* item;          // 0x08
};

// Condition of the "Check Equip" node: the item can still be equipped in the slot.
bool CombatBehaviorEquipContext::CanEquipItem() const
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->behavior->controller->inventory;
    return inventory->CanEquip(slot, item);
}
}   // namespace ns_CombatBehaviorEquipContext_CanEquipItem

// @f4 0x141106120
namespace ns_CombatBehaviorEquipContext_EquipItem {
uint64_t CombatInventory_Equip(uint64_t, uint32_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint8_t CombatBehaviorEquipContext_EquipItem(uint64_t arg1)
{
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value371 = CombatBehaviorController_pCurrentThread;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value371 + 0x158);
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value411 + 0x68);
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value501 + 0x50);
    CombatInventory_Equip(value541, value481, value281);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    return 1;
}
}   // namespace ns_CombatBehaviorEquipContext_EquipItem

// @f4 0x141106180
namespace ns_CombatBehaviorEquipContext_GetEquipmentType {
uint64_t CombatInventory_GetEquipSlot(uint64_t, uint32_t);
uint64_t CombatInventoryItemSlot_GetSlotIndex(uint64_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint32_t CombatBehaviorEquipContext_GetEquipmentType(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        const uint64_t value401 = CombatBehaviorController_pCurrentThread;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401 + 0x158);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0x68);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value511 + 0x50);
        const uint32_t value591 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult611 = CombatInventory_GetEquipSlot(value551, value591);
        if (!(callResult611 == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult821 = CombatInventoryItemSlot_GetSlotIndex(value711 + 0x28, callResult611);
            if (!(static_cast<uint32_t>(callResult821) != 0)) {
                const uint32_t value911 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                return (static_cast<uint32_t>((static_cast<int32_t>(value911) >> 8)) & 15);
            } else {
                if (!(static_cast<uint32_t>(callResult821) != 1)) {
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                    return (static_cast<uint32_t>((static_cast<int32_t>(value1111) >> 12)) & 15);
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_CombatBehaviorEquipContext_GetEquipmentType

// @f4 0x141106210
namespace ns_CombatBehaviorEquipContext_SaveGame {
// A growable byte buffer that values are appended to.
struct OutputStream;

void BGSSaveGameBuffer_ExpandBuffer(OutputStream* stream, uint32_t size) throw();

struct OutputStream {
    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

static void Append(OutputStream* stream, uint32_t value) throw()
{
    uint32_t end = stream->position + 4;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    *reinterpret_cast<uint32_t*>(stream->buffer + stream->position) = value;
    stream->position = end;
}

static void Append(OutputStream* stream, uint8_t value) throw()
{
    uint32_t end = stream->position + 1;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    stream->buffer[stream->position] = value;
    stream->position = end;
}

struct Record {
    void CombatBehaviorEquipContext_SaveGame(OutputStream* stream) throw();

    uint32_t id;
    uint32_t unk04;
    void* target;
    uint8_t flag;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(Record* record) throw();
void CombatObjectT_Save_CombatFormObject(OutputStream* stream, void* target) throw();

// Writes the record: its target, then its id and its flag.
void Record::CombatBehaviorEquipContext_SaveGame(OutputStream* stream) throw()
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(this);
    CombatObjectT_Save_CombatFormObject(stream, target);
    Append(stream, id);
    Append(stream, flag);
}
}   // namespace ns_CombatBehaviorEquipContext_SaveGame

// @f4 0x1411062a0
namespace ns_CombatBehaviorEquipContext_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

struct ValueRecord;

void CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(ValueRecord* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A value, a reference-counted object and a flag, loaded in that order after the record's first part.
struct ValueRecord
{
	unsigned int           m_value;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	bool                   m_flag;    // 10

	void CombatBehaviorEquipContext_LoadGame(LoadSource* a_source);
};

void ValueRecord::CombatBehaviorEquipContext_LoadGame(LoadSource* a_source)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(this, a_source);
	m_object = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_flag, 1, 1);
}
}   // namespace ns_CombatBehaviorEquipContext_LoadGame

// @f4 0x1411067c0
namespace ns_CombatBehaviorEquipRangedWeapon_Enter {
void CombatBehaviorEquipObject_Enter();

void CombatBehaviorEquipRangedWeapon_Enter(void)
{
    CombatBehaviorEquipObject_Enter();
    return;
}
}   // namespace ns_CombatBehaviorEquipRangedWeapon_Enter

// @f4 0x1411069a0
namespace ns_CombatBehaviorEquipSpell_Update {
struct Actor;

// A pointer handle whose 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Combat handle with its cached smart pointer, raw pointer and original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155
extern "C" unsigned tls_index;  // module TLS index

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer

// Refcounted subobject embedded in Actor; slot 1 deletes the object.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
    char pad30[0x134 - 0x30];
    unsigned weaponStateBits;  // ActorState bits: nWeaponState at bit 1
};

struct ActorSmartPtr  // src: PDB 1.10.155
{
    Actor* m_pObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6C[0x178 - 0x6C];
    ActorSmartPtr spCachedAttacker;
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

// Per-thread combat behavior thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // Ascend

// src: PDB 1.10.155
class CombatBehaviorEquipSpell
{
public:
    void Update();  // src: PC_PDB_2019 0x1411069a0
};

// src: PC_PDB_2019 0x1411069a0
void CombatBehaviorEquipSpell::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;

    unsigned iBitsLocal = controller->hAttacker.iBits;
    Actor* attacker = controller->spCachedAttacker.m_pObject;

    unsigned* selected = (unsigned*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &iBitsLocal;
    unsigned iBits = *selected;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    int weaponState = (int)((current->weaponStateBits >> 1) & 7);
    if (weaponState >= 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorEquipSpell_Update

// @f4 0x141106a90
namespace ns_CombatBehaviorEquip_lambda_ae7b9ce8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorEquip_lambda_ae7b9ce8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatBehaviorEquip_lambda_ae7b9ce8_operator_call

// @f4 0x141106ac0
namespace ns_CombatBehaviorEquip_lambda_924e7a75_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorEquip_lambda_924e7a75_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatBehaviorEquip_lambda_924e7a75_operator_call

// @f4 0x141106b20
namespace ns_CombatBehaviorEquip_lambda_06d12051_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_06d12051_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_06d12051_operator_call

// @f4 0x141106ba0
namespace ns_CombatBehaviorEquip_lambda_052cc04c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_052cc04c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_052cc04c_operator_call

// @f4 0x141106c20
namespace ns_CombatBehaviorEquip_lambda_26478e74_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorEquip_lambda_26478e74_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorEquip_lambda_26478e74_operator_call

// @f4 0x141106cb0
namespace ns_CombatBehaviorEquip_lambda_f0e344a3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorEquip_lambda_f0e344a3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_f0e344a3_operator_call

// @f4 0x141106cd0
namespace ns_CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_f0e344a3_helper_func_cdecl

// @f4 0x141106d20
namespace ns_CombatBehaviorEquip_lambda_0e826e2d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_0e826e2d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorEquip_lambda_0e826e2d_operator_call

// @f4 0x141106d70
namespace ns_CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorEquip_lambda_0e826e2d_helper_func_cdecl

// @f4 0x141106df0
namespace ns_CombatBehaviorEquip_lambda_9c64fc20_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorEquip_lambda_9c64fc20_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatBehaviorEquip_lambda_9c64fc20_operator_call

// @f4 0x141106e40
namespace ns_CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorEquip_lambda_9c64fc20_helper_func_cdecl

// @f4 0x141106ec0
namespace ns_CombatBehaviorEquip_lambda_dc8e353c_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorEquip_lambda_dc8e353c_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_CombatBehaviorEquip_lambda_dc8e353c_operator_call

// @f4 0x141106f00
namespace ns_CombatBehaviorEquip_lambda_0a0e6669_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorEquip_lambda_0a0e6669_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_CombatBehaviorEquip_lambda_0a0e6669_operator_call

// @f4 0x141106f90
namespace ns_CombatBehaviorEquip_lambda_5c2196ff_operator_call {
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

uint32_t CombatBehaviorEquip_lambda_5c2196ff_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_CombatBehaviorEquip_lambda_5c2196ff_operator_call

// @f4 0x141107010
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_abac9ed5

// @f4 0x141107090
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6e943b1b_lambda_0f0c0ac1

// @f4 0x141107160
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext {
struct Item;
struct Key;

bool FindCombatBlackboardMember(Item* item, const Key* key);

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    Item* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext(const Key* key);
};

// Returns the first item that matches the key; null when none does.
Item* Array::CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext(const Key* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (FindCombatBlackboardMember(static_cast<Item**>(data)[i], key))
        {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Item**>(data)[found] : NULL;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorEquipContext

// @f4 0x141107290
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorEquipContext

// @f4 0x1411073f0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorEquipContext

// @f4 0x142abd110
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip

// @f4 0x142abd140
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorEquip {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorEquip()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorEquip

// @f4 0x142abd150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip

// @f4 0x142abd160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip

// @f4 0x142abd170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip

// @f4 0x142abd180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip

// @f4 0x142abd190
namespace ns_init_DEG_15_CombatBehaviorEquip {
extern float DEG_1_CombatBehaviorEquip;
extern float DEG_15_CombatBehaviorEquip;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorEquip()
{
    DEG_15_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorEquip

// @f4 0x142abd1b0
namespace ns_init_DEG_1_CombatBehaviorEquip {
extern float DEG_TO_RAD_CombatBehaviorEquip;
extern float DEG_1_CombatBehaviorEquip;

void init_DEG_1_CombatBehaviorEquip()
{
    DEG_1_CombatBehaviorEquip = DEG_TO_RAD_CombatBehaviorEquip;
}
}   // namespace ns_init_DEG_1_CombatBehaviorEquip

// @f4 0x142abd1d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorEquip {
extern unsigned char EmptyIdentifierSC_CombatBehaviorEquip[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorEquip()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorEquip, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorEquip

// @f4 0x142abd1e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip {
extern float fHk2BSScaleSC_CombatBehaviorEquip;
extern float fBS2HkScaleSC_CombatBehaviorEquip;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip()
{
    fBS2HkScaleSC_CombatBehaviorEquip = 1.0f / fHk2BSScaleSC_CombatBehaviorEquip;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorEquip

// @f4 0x142abd200
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip {
extern float DEG_15_CombatBehaviorEquip;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorEquip;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorEquip = DEG_15_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorEquip

// @f4 0x142abd220
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip {
extern float DEG_15_CombatBehaviorEquip;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip = DEG_15_CombatBehaviorEquip;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorEquip

// @f4 0x142abd240
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip {
extern float DEG_1_CombatBehaviorEquip;
extern float fSmallAngleS_CombatBehaviorEquip;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip()
{
    fSmallAngleS_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorEquip

// @f4 0x142abd260
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip {
extern float DEG_1_CombatBehaviorEquip;
extern float fSmallAngleSpeedS_CombatBehaviorEquip;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip()
{
    fSmallAngleSpeedS_CombatBehaviorEquip = DEG_1_CombatBehaviorEquip;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorEquip

// @f4 0x142abd280
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorEquip {
extern float fBS2HkScaleSC_CombatBehaviorEquip;
extern float vBS2HkScaleSC_CombatBehaviorEquip;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorEquip;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorEquip;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorEquip()
{
	vBS2HkScaleSC_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorEquip = fBS2HkScaleSC_CombatBehaviorEquip;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorEquip

// @f4 0x142abd2b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip {
extern float fHk2BSScaleSC_CombatBehaviorEquip;
extern float vHk2BSScaleSC_CombatBehaviorEquip;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorEquip;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorEquip;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip()
{
	vHk2BSScaleSC_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorEquip = fHk2BSScaleSC_CombatBehaviorEquip;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorEquip

// @f4 0x142bebf60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorEquip

// @f4 0x142bebfc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorEquip

// @f4 0x142bebfd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorEquip

// @f4 0x142bebfe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorEquip

// @f4 0x142bebff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorEquip
