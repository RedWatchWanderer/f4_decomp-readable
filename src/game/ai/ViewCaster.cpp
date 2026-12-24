// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <utility>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <type_traits>

// @f4 0x1409ddae0
namespace ns_lambda_3917b636_operator_call_ViewCaster {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_ViewCaster(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ViewCaster

// @f4 0x1409ddb30
namespace ns_lambda_4b841932_operator_call_ViewCaster {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_ViewCaster(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_ViewCaster

// @f4 0x1409ddc10
namespace ns_ViewCasterUpdateData_ctor {
class NiAVObject;
class HandleManager;

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0
};

class Actor
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>((uiFlags >> 17) & 0xF); }

    uint8_t unk000[0x130];
    uint32_t uiFlags;
};

class PlayerCharacter
{
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iHandle(arRhs.iHandle) {}

    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            Value = arValue;
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct ViewCasterData
{
    BSPointerHandle<TESObjectREFR> hActivatePickRef;
    BSPointerHandle<TESObjectREFR> hMagnetismRef;
    BSPointerHandle<TESObjectREFR> hTelekinesisPickRef;
    BSPointerHandle<TESObjectREFR> hDialoguePickRef;
    NiAVObject* pAVObject;
    NiAVObject* pShapeCastAVObject;
    uint32_t uiCollisionGroup;
};

struct ViewCasterUpdateData
{
    ViewCasterUpdateData(const ViewCasterData& arVCData);

    ViewCasterData CurrentVCData;
    bool PlayerShouldActivate;
    BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

extern PlayerCharacter* pPlayer_2;
Actor* GetAsActor_TESForm(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x1409ddc10
ViewCasterUpdateData::ViewCasterUpdateData(const ViewCasterData& arVCData)
    : CurrentVCData(arVCData), PlayerShouldActivate(false)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrentVCData.hActivatePickRef, spRef);
    NiPointer<TESObjectREFR> spHeld = spRef;
    if (spHeld.m_pObject)
    {
        PlayerShouldActivate = pPlayer_2->CloseEnoughForPlayerToActivate(spHeld.m_pObject);
        Actor* pActor = GetAsActor_TESForm(spHeld.m_pObject);
        if (pActor)
            eActorLifeState = pActor->GetLifeState();
        spHeld.m_pObject->DecRefCount();
    }
}
}   // namespace ns_ViewCasterUpdateData_ctor

// @f4 0x1409ddd50
namespace ns_ViewCasterBase_ctor {
// The event source being constructed.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x5c];
    uint8_t    field5c;   // +0x5c
    uint8_t    pad05d[3];
    BSSpinLock field60;   // +0x60
};

// Initialises the event-source base.  src: reasoned name
extern "C" void BSTValueEventSource_ViewCasterUpdateEvent_ctor(Object* self);
// Initialises the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* lock);

// Constructs the event source and its lock.  src: reasoned name
Object* ViewCasterBase_ctor(Object* self)
{
    BSTValueEventSource_ViewCasterUpdateEvent_ctor(self);
    self->field5c = 0;
    *BSReadWriteLock_ctor(&self->field60);
    return self;
}
}   // namespace ns_ViewCasterBase_ctor

// @f4 0x1409ddd80
namespace ns_ViewCasterBase_dtor {
extern const unsigned char BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
extern const unsigned char BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_117;

extern void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(void* a1);
extern void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(void* a1, void* a2);

// ViewCasterBase // src: PDB 1.10.155
struct ViewCasterBase
{
  const void* vftable;                 // +0x00  ViewCasterEvent.__vftable
  char gap0[0x30];                     // +0x08
  unsigned char optionalData;          // +0x38  OptionalValue.AlignedBuffer byte
  char gap1[0x07];                     // +0x39
  bool optionalHasValue;               // +0x40  OptionalValue.hasValue
  char gap2[0x1b];                     // +0x41
  bool pickContactPointHasValue;       // +0x5c  PickContactPoint.hasValue
  char gap3[0x20];                     // +0x5d
};

// ViewCasterBase::~ViewCasterBase // src: PDB 1.10.155
void ViewCasterBase_dtor(ViewCasterBase* this_ptr)
{
  if (this_ptr->pickContactPointHasValue)
    this_ptr->pickContactPointHasValue = false;

  this_ptr->vftable = BSTValueEventSource_ViewCasterUpdateEvent_vftable;

  if (BSTSingletonSDMBase_pinstanceS_117 != 0)
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_117 + 0x10), this_ptr);

  BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(this_ptr);

  if (this_ptr->optionalHasValue)
  {
    if (this_ptr->optionalData != 0)
      this_ptr->optionalData = 0;
    this_ptr->optionalHasValue = false;
  }

  this_ptr->vftable = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
}
}   // namespace ns_ViewCasterBase_dtor

// @f4 0x1409dddf0
namespace ns_ViewCasterBase_QActivatePickRef {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" uint32_t* ViewCasterBase_GetViewCasterDataRef(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x60];
    uint8_t m_kLock[8];  // 0x60
};

// src: reasoned name — a scoped lock.
struct Guard
{
    void* m_pLock;

    Guard(void* lock) : m_pLock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~Guard()
    {
        if (m_pLock)
            BSReadWriteLock_UnlockRead(m_pLock);
    }
};

// src: reasoned name — reads the current value under the lock.
uint32_t* ViewCasterBase_QActivatePickRef(Self* self, uint32_t* out)
{
    Guard guard(self->m_kLock);

    uint32_t* value = ViewCasterBase_GetViewCasterDataRef(self);
    *out = *value;

    return out;
}
}   // namespace ns_ViewCasterBase_QActivatePickRef

// @f4 0x1409dde50
namespace ns_ViewCasterBase_QMagnetismRef {
// The value the inner lookup returns; the dword of interest is at +0x04.
// src: reasoned name
struct Result {
    uint32_t pad00;
    uint32_t field04;   // +0x04
};

// The object owning the spin lock at +0x60.  src: reasoned name
struct Object {
    uint8_t    pad000[0x60];
    BSSpinLock lock;    // +0x60
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" Result* ViewCasterBase_GetViewCasterDataRef(Object* self);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Reads the inner value under the object's lock.  src: reasoned name
uint32_t* ViewCasterBase_QMagnetismRef(Object* self, uint32_t* out)
{
    LockGuard guard(self->lock);

    Result* result = ViewCasterBase_GetViewCasterDataRef(self);
    uint32_t& value = result->field04;
    *out = value;

    return out;
}
}   // namespace ns_ViewCasterBase_QMagnetismRef

// @f4 0x1409ddeb0
namespace ns_ViewCasterBase_QTelekinesisPickRef {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry
{
    char pad00[8];
    uint32_t value;
};

struct Owner
{
    char pad00[0x60];
    BSReadWriteLock lock;

    Entry* ViewCasterBase_GetViewCasterDataRef() throw();
    uint32_t* ViewCasterBase_QTelekinesisPickRef(uint32_t* out);
};

uint32_t* Owner::ViewCasterBase_QTelekinesisPickRef(uint32_t* out)
{
    BSAutoWriteLock guard(&lock);
    uint32_t* value = &ViewCasterBase_GetViewCasterDataRef()->value;
    *out = *value;
    return out;
}
}   // namespace ns_ViewCasterBase_QTelekinesisPickRef

// @f4 0x1409ddf10
namespace ns_ViewCasterBase_ResetViewCaster {
void BSSpinLock_Lock(BSSpinLock*, unsigned int) throw();
struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSReadWriteLock {
    unsigned int owner; unsigned int count;
    void LockForWrite() throw();
    void UnlockWrite() throw();
};
struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~WriteGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};
struct Mgr {
    char pad[0x40]; bool pending; char pad2[7]; BSSpinLock spin; char pad3[0xc]; bool active; char pad4[3]; BSReadWriteLock rw;
    void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue() throw();
    void ViewCasterBase_ResetViewCaster();
};
void Mgr::ViewCasterBase_ResetViewCaster() {
    WriteGuard w(&rw);
    bool p;
    {
        ScopedSpinLock s(&spin);
        p = pending;
    }
    if (p) BSTValueEventSource_ViewCasterUpdateEvent_ClearValue();
    if (active) active = false;
}
}   // namespace ns_ViewCasterBase_ResetViewCaster

// @f4 0x1409de140
namespace ns_ViewCasterBase_GetViewCasterDataRef {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);

extern uint64_t emptyDataSC_pAVObject;
extern uint64_t emptyDataSC_pShapeCastAVObject;
extern uint32_t emptyDataSC_uiCollisionGroup;
extern uint32_t S3_ViewCaster;
extern uint32_t emptyDataSC;
extern uint32_t emptyDataSC_hMagnetismRef_iBits;
extern uint32_t emptyDataSC_hTelekinesisPickRef_iBits;
extern uint32_t emptyDataSC_hDialoguePickRef_iBits;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Object
{
    uint8_t unk00[0x08];
    uint8_t unk08[0x38];
    uint8_t flag40;
    uint8_t unk41[0x07];
    BSSpinLock lock;
};

void* ViewCasterBase_GetViewCasterDataRef(Object* object)
{
    if ((S3_ViewCaster & 1) == 0)
    {
        S3_ViewCaster |= 1;
        emptyDataSC_pAVObject = 0;
        emptyDataSC_pShapeCastAVObject = 0;
        emptyDataSC_uiCollisionGroup = 0;
        uint32_t value = BSUntypedPointerHandle_21_5_hNull;
        emptyDataSC = value;
        emptyDataSC_hMagnetismRef_iBits = value;
        emptyDataSC_hTelekinesisPickRef_iBits = value;
        emptyDataSC_hDialoguePickRef_iBits = value;
    }

    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);

    uint8_t flag = object->flag40;

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    void* result;
    if (flag != 0)
        result = object->unk08;
    else
        result = &emptyDataSC;

    return result;
}
}   // namespace ns_ViewCasterBase_GetViewCasterDataRef

// @f4 0x1409e2290
namespace ns_lambda_799fa35f_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_799fa35f_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_799fa35f_operator_call

// @f4 0x1409e22c0
namespace ns_lambda_f4ea12b0_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_f4ea12b0_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_f4ea12b0_operator_call

// @f4 0x1409e2330
namespace ns_IsPreferrablePickTarget {
bool TESContainer_ContainerCanHoldForm(void* object);  // the test

// src: reasoned name. True when the first object passes 0x14014f2a0 and the second does not.
bool IsPreferrablePickTarget(void* first, void* second)
{
    if (TESContainer_ContainerCanHoldForm(first) && !TESContainer_ContainerCanHoldForm(second)) {
        return true;
    }
    return false;
}
}   // namespace ns_IsPreferrablePickTarget

// @f4 0x1409e2380
namespace ns_lambda_49e2f1db_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_49e2f1db_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_49e2f1db_operator_call

// @f4 0x1409e2400
namespace ns_lambda_eb40c884_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_eb40c884_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_eb40c884_operator_call

// @f4 0x1409e2480
namespace ns_lambda_c2f13101_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c2f13101_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_c2f13101_operator_call

// @f4 0x1409e2510
namespace ns_lambda_4d2f84cf_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2f84cf_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4d2f84cf_operator_call

// @f4 0x1409e2560
namespace ns_lambda_4d2f84cf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4d2f84cf_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4d2f84cf_helper_func_cdecl

// @f4 0x1409e25e0
namespace ns_lambda_add2af96_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_add2af96_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_add2af96_operator_call

// @f4 0x1409e2600
namespace ns_lambda_add2af96_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_add2af96_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_add2af96_helper_func_cdecl

// @f4 0x1409e2670
namespace ns_lambda_afd38710_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afd38710_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_afd38710_operator_call

// @f4 0x1409e26c0
namespace ns_lambda_afd38710_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afd38710_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_afd38710_helper_func_cdecl

// @f4 0x1409e2760
namespace ns_lambda_fa875928_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fa875928_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_fa875928_operator_call

// @f4 0x1409e27a0
namespace ns_lambda_4cb1c43f_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_4cb1c43f_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_4cb1c43f_operator_call

// @f4 0x1409e27e0
namespace ns_lambda_6ef69c79_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6ef69c79_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_6ef69c79_operator_call

// @f4 0x1409e2810
namespace ns_ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x40 under its spin lock at +0x48.
struct LockedReadyOwner_48_40 {
    char unk000[0x40];
    bool ready;  // 40
    char unk041[0x7];
    BSSpinLock lock;  // 48
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(LockedReadyOwner_48_40* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent(LockedReadyOwner_48_40* owner, int32_t check)
{
    if (check) {
        bool ready;
        {
            BSAutoSpinLock locker(&owner->lock);
            ready = owner->ready;
        }
        if (!ready) {
            return false;
        }
    }
    BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(owner);
    return true;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent

// @f4 0x1409e2900
namespace ns_Find_ViewCaster {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ViewCaster(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ViewCaster

// @f4 0x1409e2950
namespace ns_Find_ViewCaster_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_ViewCaster_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ViewCaster_2

// @f4 0x1409e29a0
namespace ns_Find_ViewCaster_3 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ViewCaster_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ViewCaster_3

// @f4 0x1409e29f0
namespace ns_Find_ViewCaster_4 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_ViewCaster_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ViewCaster_4

// @f4 0x1409e2a40
namespace ns_BSTSingletonSDM_InitSDM_ViewCaster {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ViewCaster(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_25;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_117;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_ViewCaster(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117 = BSTGlobalEvent_EventSource_ctor_ViewCaster(&BSTSingletonSDMOpStaticBuffer_cBuffer_25, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ViewCaster

// @f4 0x1409e2a70
namespace ns_BSTSingletonSDM_InitSDM_ViewCaster_2 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_26;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_ViewCaster_2(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118 = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_26, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ViewCaster_2

// @f4 0x1409e2aa0
namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ViewCaster(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_25;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_117;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_ViewCaster(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117 = BSTGlobalEvent_EventSource_ctor_ViewCaster(&BSTSingletonSDMOpStaticBuffer_cBuffer_25, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster

// @f4 0x1409e2ad0
namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster_2 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_26;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_118;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_ViewCaster_2(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118 = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_26, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster_2

// @f4 0x1409e2b00
namespace ns_IsInArray_ViewCaster {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ViewCaster(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ViewCaster

// @f4 0x1409e2b60
namespace ns_IsInArray_ViewCaster_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ViewCaster_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ViewCaster_2

// @f4 0x1409e2bc0
namespace ns_IsInArray_ViewCaster_3 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ViewCaster_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ViewCaster_3

// @f4 0x1409e2c20
namespace ns_IsInArray_ViewCaster_4 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ViewCaster_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ViewCaster_4

// @f4 0x1409e2c80
namespace ns_BSTGlobalEvent_Notify_ViewCasterUpdateEvent {
// BSTGlobalEvent_Notify_ViewCasterUpdateEvent: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_118;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_26;
extern "C" void* BSTSingletonSDMBase_pinstanceS_8;
extern "C" void* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(void*, void*);
extern "C" void BSTEventSource_ViewCasterUpdateEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_ViewCasterUpdateEvent(void* self) {
    void* p = BSTSingletonSDMBase_pinstanceS_118;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_26, (char*)BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_118 = p;
    }
    BSTEventSource_ViewCasterUpdateEvent_Notify((char*)p + 0x10, self);
}
}   // namespace ns_BSTGlobalEvent_Notify_ViewCasterUpdateEvent

// @f4 0x1409e2cd0
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent {
// BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_117;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_25;
extern "C" void* BSTSingletonSDMBase_pinstanceS_8;
extern "C" void* BSTGlobalEvent_EventSource_ctor_ViewCaster(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(void*, void*);

void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent(void* self) {
    void* p = BSTSingletonSDMBase_pinstanceS_117;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_ViewCaster(&BSTSingletonSDMOpStaticBuffer_cBuffer_25, (char*)BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_117 = p;
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink((char*)p + 0x10, self);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e2d40
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_ViewCaster(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_ViewCaster(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster

// @f4 0x1409e2ed0
namespace ns_BSTArray_ctor_ViewCaster {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ViewCaster(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ViewCaster

// @f4 0x1409e2ef0
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1409e2f40
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1409e2f40 {
public:
    BSTEventSource_1409e2f40();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1409e2f40::BSTEventSource_1409e2f40() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_ctor

// @f4 0x1409e2fb0
namespace ns_BSTEventSource_ViewCasterUpdateEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1409e2fb0 {
public:
    BSTEventSource_1409e2fb0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1409e2fb0::BSTEventSource_1409e2fb0() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_ctor

// @f4 0x1409e32a0
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ctor {
extern "C" void* BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_117;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_8;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_25[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_ViewCaster(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(void* self);

struct LockFields {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields() : owningThread(0), lockCount(0) {}
};

struct PadBase {
    uint8_t pad00[0x38];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_ViewCasterUpdateEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VViewCasterUpdateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117 = BSTGlobalEvent_EventSource_ctor_ViewCaster(BSTSingletonSDMOpStaticBuffer_cBuffer_25, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_117 + 0x10, this);
    BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ctor

// @f4 0x1409e3580
namespace ns_BSTArray_dtor_ViewCaster {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ViewCaster();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::BSTArray_dtor_ViewCaster()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ViewCaster

// @f4 0x1409e35c0
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkViewCasterUpdateEventPtrArray::BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1409e3630
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor

// @f4 0x1409e36d0
namespace ns_BSTEventSource_ViewCasterUpdateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ViewCasterUpdateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ViewCasterUpdateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e3860
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned char u38;
	char pad39[0x7];
	unsigned char u40;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_117;
extern void* BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern void* BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(unsigned __int64, Object*);
void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(Object*);

void BSTValueEventSource_ViewCasterUpdateEvent_dtor(Object* apThis)
{
	apThis->pVtable = BSTValueEventSource_ViewCasterUpdateEvent_vftable;
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_117;
	if (v0)
	{
	BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(v0 + 0x10, apThis);
	}
	BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(apThis);
	if (apThis->u40)
	{
	if (apThis->u38)
	{
	apThis->u38 = 0;
	}
	apThis->u40 = 0;
	}
	apThis->pVtable = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e38c0
namespace ns_BSTGlobalEvent_EventSource_dtor_ViewCaster {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_117;

struct EventSource1409e38c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_ViewCaster();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38c0::BSTGlobalEvent_EventSource_dtor_ViewCaster()
{
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_117 = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ViewCaster

// @f4 0x1409e38f0
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_118;

struct EventSource1409e38f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ViewCasterUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38f0::BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor()
{
    BSTEventSource_ViewCasterUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_118 = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e3980
namespace ns_hkRefPtr_hknpSphereShape_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpSphereShape_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpSphereShape_operator_assign

// @f4 0x1409e3a40
namespace ns_ViewCasterUpdateData_operator_assign {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    void Reset()
    {
        if (engaged)
            engaged = false;
    }

    Optional& operator=(const Optional& other)
    {
        if (&other != this)
        {
            if (other.engaged)
            {
                if (engaged)
                {
                    value = other.value;
                }
                else
                {
                    value = other.value;
                    engaged = true;
                }
            }
            else
            {
                Reset();
            }
        }
        return *this;
    }
};

struct SnapshotData
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
    Optional<uint32_t> unk2C;

    SnapshotData& ViewCasterUpdateData_operator_assign(const SnapshotData& other);
};

SnapshotData& SnapshotData::ViewCasterUpdateData_operator_assign(const SnapshotData& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk28 = other.unk28;
    unk2C = other.unk2C;
    return *this;
}
}   // namespace ns_ViewCasterUpdateData_operator_assign

// @f4 0x1409e3ab0
namespace ns_BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne {
class NiObject {
public:
    bool BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace ns_BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne

// @f4 0x1409e3ac0
namespace ns_BSTArray_operator_index_ViewCaster {
// BSTArray_operator_index_ViewCaster: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_ViewCaster(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_ViewCaster(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_operator_index_ViewCaster

// @f4 0x1409e3ad0
namespace ns_BSTArray_operator_index_ViewCaster_2 {
// BSTArray_operator_index_ViewCaster_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_ViewCaster_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_ViewCaster_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_operator_index_ViewCaster_2

// @f4 0x1409e3ae0
namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_mul {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_mul(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_mul

// @f4 0x1409e3af0
namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc

// @f4 0x1409e3b00
namespace ns_ArrayEqualFunctor_operator_call_ViewCaster {
bool ArrayEqualFunctor_operator_call_ViewCaster(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_ViewCaster

// @f4 0x1409e3b10
namespace ns_ArrayEqualFunctor_operator_call_ViewCaster_2 {
bool ArrayEqualFunctor_operator_call_ViewCaster_2(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_ViewCaster_2

// @f4 0x1409e3b20
namespace ns_BSTEventSink_scalar_deleting_dtor_ViewCaster {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ViewCaster(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ViewCaster

// @f4 0x1409e3b70
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

class ViewCasterUpdateEvent;

struct EventSourceOwner
{
    uint8_t unk00[0x10];
    uint64_t sinkList;
};
extern EventSourceOwner* BSTSingletonSDMBase_pinstanceS_117;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(void* sinkList, void* sink) throw();

template <class T>
class BSTValueRequestEvent
{
public:
    T* value;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& event) = 0;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    bool hasPending;
    uint8_t unk39[7];
    bool hasValue;

    virtual ~BSTValueEventSource();
    virtual void ProcessEvent(const BSTValueRequestEvent<T>& event) {}
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(void* source) throw();

template <class T>
BSTValueEventSource<T>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_117)
    {
        BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_117->sinkList, this);
    }
    BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(this);
    if (hasValue)
    {
        if (hasPending)
        {
            hasPending = false;
        }
        hasValue = false;
    }
}

BSTValueEventSource<ViewCasterUpdateEvent>* BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor(BSTValueEventSource<ViewCasterUpdateEvent>* source, unsigned int flags)
{
    source->BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, source, false);
    }
    return source;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x1409e3c10
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ViewCaster {
extern void* BSTSingletonSDMBase_pinstanceS_117;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_117 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ViewCaster

// @f4 0x1409e3c80
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_118;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ViewCasterUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_ViewCasterUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_118 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x1409e3cf0
namespace ns_ViewCasterUpdateData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x30.
struct OptionalHolderF30 {
    char unk00[0x30];
    bool present;  // 30
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF30* ViewCasterUpdateData_scalar_deleting_dtor(OptionalHolderF30* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_ViewCasterUpdateData_scalar_deleting_dtor

// @f4 0x1409e3d40
namespace ns_BSTArray_Add_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the pointer at item to the end of the array and returns its index, or 0xFFFFFFFF when it could not grow.
uint32_t BSTArray_Add_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent(PointerArray* array, void* const* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e3da0
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x1409e3e00
namespace ns_BSTArray_AddUninitialized_ViewCaster {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_ViewCaster(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_ViewCaster

// @f4 0x1409e3e40
namespace ns_BSTArray_AddUninitialized_ViewCaster_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_ViewCaster_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_ViewCaster_2

// @f4 0x1409e3fc0
namespace ns_BSTArray_Clear_ViewCaster {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ViewCaster

// @f4 0x1409e3ff0
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1409e4060
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(void* object);

struct StateHolder {
    uint8_t unk000[0x38];
    uint8_t innerFlag;
    uint8_t unk039[0x07];
    uint8_t outerFlag;
    uint8_t unk041[0x07];
    BSSpinLock lock;
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(StateHolder* holder)
{
    BSSpinLock* lock = &holder->lock;
    BSSpinLock_Lock(lock, 0);

    if (holder->outerFlag != 0)
    {
        if (holder->innerFlag != 0)
            holder->innerFlag = 0;
        holder->outerFlag = 0;
    }

    BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(holder);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ClearValue

// @f4 0x1409e4260
namespace ns_BSTSingletonSDM_KillSDM_ViewCaster {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_117;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_117 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ViewCaster

// @f4 0x1409e4290
namespace ns_BSTSingletonSDM_KillSDM_ViewCaster_2 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_118;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_118 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ViewCaster_2

// @f4 0x1409e42c0
namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_117;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_117 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster

// @f4 0x1409e42f0
namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster_2 {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_118;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_118 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster_2

// @f4 0x1409e4320
namespace ns_BSTArray_MoveItems_ViewCaster {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_ViewCaster(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_ViewCaster

// @f4 0x1409e4350
namespace ns_BSTArray_MoveItems_ViewCaster_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_ViewCaster_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_ViewCaster_2

// @f4 0x1409e4380
namespace ns_BSTEventSource_ViewCasterUpdateEvent_Notify {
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

    void BSTEventSource_ViewCasterUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ViewCasterUpdateEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_Notify

// @f4 0x1409e46e0
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent {
struct SpinLock
{
    long owner;
    volatile long count;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    SpinLock* lock;

    void Enter(SpinLock* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct StoredRequest
{
    uint32_t sourceId;
    uint32_t targetId;
    uint32_t type;
    uint32_t flags;
    const void* source;
    const void* target;
    uint32_t priority;
    __declspec(align(8)) bool queued;
    uint32_t overridePriority;
    bool hasOverride;

    StoredRequest() {}

    explicit StoredRequest(const StoredRequest& request)
        : sourceId(request.sourceId), targetId(request.targetId),
          type(request.type), flags(request.flags), source(request.source),
          target(request.target), priority(request.priority), queued(request.queued),
          hasOverride(false)
    {
        if (request.hasOverride)
        {
            overridePriority = request.overridePriority;
            hasOverride = true;
        }
    }
};

struct RequestSnapshot
{
    StoredRequest request;
    bool active;

    RequestSnapshot() : active(false) {}

    explicit RequestSnapshot(const StoredRequest& source)
        : request(source), active(true) {}
};
struct RequestSink;
struct SinkDispatch
{
    void (*destroy)(RequestSink*);
    void (*receive)(RequestSink*, const RequestSnapshot*, uint32_t);
};
struct RequestSink
{
    const SinkDispatch* dispatch;
};

struct RequestState
{
    void* dispatch;
    StoredRequest request;
    bool active;
    __declspec(align(8)) SpinLock lock;

    uint32_t BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent(RequestSink* const& output);
};

uint32_t RequestState::BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent(RequestSink* const& output)
{
    ScopedLock guard;
    guard.Enter(&lock);
    RequestSink* sink = output;
    if (active)
    {
        RequestSnapshot snapshot(request);
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    else
    {
        RequestSnapshot snapshot;
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    guard.Leave();
    return 0;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent

// @f4 0x1409e47c0
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ViewCaster {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
struct BSTValueRequestEvent;
struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* BSTSingletonSDMBase_pinstanceS_117;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_117) {
        BSTSingletonSDMBase_pinstanceS_117->~EventSource();
        BSTSingletonSDMBase_pinstanceS_117 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ViewCaster

// @f4 0x1409e4800
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >* BSTSingletonSDMBase_pinstanceS_118;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118->~EventSource();
        BSTSingletonSDMBase_pinstanceS_118 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ProcessEvent

// @f4 0x1409e4930
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x40 guarded by the lock at +0x48.
struct LockedFlagF40L48 {
    char unk00[0x40];
    bool flag;            // 40
    char pad[0x7];
    BSSpinLock lock;      // 48
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_ViewCasterUpdateEvent_QHasValue(LockedFlagF40L48* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_QHasValue

// @f4 0x1409e4ab0
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink

// @f4 0x1409e4c60
namespace ns_BSTArray_RemoveFast_ViewCaster {
void BSTArray_RemoveFast_ViewCaster(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ViewCaster

// @f4 0x1409e4cc0
namespace ns_BSTArray_RemoveFast_ViewCaster_2 {
void BSTArray_RemoveFast_ViewCaster_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ViewCaster_2

// @f4 0x1409e4d20
namespace ns_BSTOptional_ViewCasterUpdateData_SetValue {
struct OptInt {
    int32_t value;   // 00
    bool engaged;    // 04
    OptInt(const OptInt& o) : engaged(false)
    {
        if (o.engaged) {
            new (&value) int32_t(o.value);
            engaged = true;
        }
    }
};

struct Data {
    uint32_t a, b, c, d;  // 00
    uint64_t e;           // 10
    uint64_t f;           // 18
    uint32_t g;           // 20
    uint32_t pad24;
    uint8_t h;            // 28
    OptInt opt;  // 2c
    Data(const Data& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), opt(o.opt) {}
};

struct Optional {
    Data data;   // 00
    bool engaged;         // 38
    void BSTOptional_ViewCasterUpdateData_SetValue(const Data& value);
};

void ViewCasterUpdateData_operator_assign(Optional* self, const Data& value);

void Optional::BSTOptional_ViewCasterUpdateData_SetValue(const Data& value)
{
    if (engaged) {
        ViewCasterUpdateData_operator_assign(this, value);
        return;
    }
    new (&data) Data(value);
    engaged = true;
}
}   // namespace ns_BSTOptional_ViewCasterUpdateData_SetValue

// @f4 0x1409e4d80
namespace ns_BSTOptional_NiPoint3_SetValue {
void BSTOptional_NiPoint3_SetValue(char* self, const float* val) {
    float* dst = (float*)self;
    if (self[0xC]) {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
    } else {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
        self[0xC] = 1;
    }
}
}   // namespace ns_BSTOptional_NiPoint3_SetValue

// @f4 0x1409e4da0
namespace ns_BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster {
uint32_t BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    if (value1 != 0) {
        return value2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x4) = 1;
    return value2;
}
}   // namespace ns_BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster

// @f4 0x1409e4db0
namespace ns_BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster_2(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace ns_BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster_2

// @f4 0x1409e4dc0
namespace ns_BSTOptional_ViewCasterUpdateData_SetValueIfDifferent {
enum ACTOR_LIFE_STATE
{
	ACTOR_LIFE_STATE_ALIVE = 0
};

template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (!hasValue)
			return 0;
		return Value().IsEqual(arValue);
	}

	void CopyFrom(const BSTOptional& arOther)
	{
		hasValue = false;
		if (arOther.hasValue)
		{
			T* pValue = &Value();
			*pValue = arOther.Value();
			hasValue = true;
		}
	}

	bool SetValueIfDifferent(const T& arValue);

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

struct ViewCasterData
{
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t unk0C;
	uint64_t unk10;
	uint64_t unk18;
	uint32_t unk20;
};

struct ViewCasterUpdateData
{
	ViewCasterUpdateData& operator=(const ViewCasterUpdateData& arOther);

	int IsEqual(const ViewCasterUpdateData& arOther) const
	{
		if (PlayerShouldActivate != arOther.PlayerShouldActivate)
			return 0;
		if (eActorLifeState.hasValue != arOther.eActorLifeState.hasValue)
			return 0;
		if (eActorLifeState.hasValue && eActorLifeState.Value() != arOther.eActorLifeState.Value())
			return 0;
		if (CurrentVCData.unk00 != arOther.CurrentVCData.unk00 || CurrentVCData.unk04 != arOther.CurrentVCData.unk04 ||
			CurrentVCData.unk08 != arOther.CurrentVCData.unk08 || CurrentVCData.unk0C != arOther.CurrentVCData.unk0C ||
			CurrentVCData.unk10 != arOther.CurrentVCData.unk10 || CurrentVCData.unk18 != arOther.CurrentVCData.unk18 ||
			CurrentVCData.unk20 != arOther.CurrentVCData.unk20)
			return 0;
		return 1;
	}

	void CopyFrom(const ViewCasterUpdateData& arOther)
	{
		CurrentVCData.unk00 = arOther.CurrentVCData.unk00;
		CurrentVCData.unk04 = arOther.CurrentVCData.unk04;
		CurrentVCData.unk08 = arOther.CurrentVCData.unk08;
		CurrentVCData.unk0C = arOther.CurrentVCData.unk0C;
		CurrentVCData.unk10 = arOther.CurrentVCData.unk10;
		CurrentVCData.unk18 = arOther.CurrentVCData.unk18;
		CurrentVCData.unk20 = arOther.CurrentVCData.unk20;
		PlayerShouldActivate = arOther.PlayerShouldActivate;
		eActorLifeState.CopyFrom(arOther.eActorLifeState);
	}

	ViewCasterData CurrentVCData;
	bool PlayerShouldActivate;
	BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

// src: PC_PDB_2019 0x1409e4dc0
template <>
bool BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent(const ViewCasterUpdateData& arValue)
{
	uint8_t bSame = HasEqualValue(arValue);
	bool bDifferent = bSame == 0;
	if (bDifferent)
	{
		if (hasValue)
		{
			Value() = arValue;
		}
		else
		{
			Value().CopyFrom(arValue);
			hasValue = true;
		}
	}
	return bDifferent;
}
}   // namespace ns_BSTOptional_ViewCasterUpdateData_SetValueIfDifferent

// @f4 0x1409e4eb0
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x48.
struct LockedValueOwner48 {
    void* vtable;          // 00
    char value[0x40];      // 08
    BSSpinLock lock;       // 48
};

bool BSTOptional_ViewCasterUpdateData_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(LockedValueOwner48* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent(LockedValueOwner48* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_ViewCasterUpdateData_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent

// @f4 0x1409e4f40
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ViewCaster(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ViewCaster(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink

// @f4 0x142a74ae0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster

// @f4 0x142a74b10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster

// @f4 0x142a74b20
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ViewCaster {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ViewCaster

// @f4 0x142a74b70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster

// @f4 0x142a74b80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2

// @f4 0x142a74b90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3

// @f4 0x142a74ba0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4

// @f4 0x142a74bb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5

// @f4 0x142a74bc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6;

void init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6

// @f4 0x142a74bd0
namespace ns_init_DEG_15_ViewCaster {
extern float DEG_1_ViewCaster;
extern float real_41700000;
extern float DEG_15_ViewCaster;

void init_DEG_15_ViewCaster()
{
	DEG_15_ViewCaster = real_41700000 * DEG_1_ViewCaster;
}
}   // namespace ns_init_DEG_15_ViewCaster

// @f4 0x142a74bf0
namespace ns_init_DEG_180_ViewCaster {
extern float DEG_1_ViewCaster;
extern float real_43340000;
extern float DEG_180_ViewCaster;

void init_DEG_180_ViewCaster()
{
	DEG_180_ViewCaster = real_43340000 * DEG_1_ViewCaster;
}
}   // namespace ns_init_DEG_180_ViewCaster

// @f4 0x142a74c10
namespace ns_init_DEG_1_ViewCaster {
extern float DEG_TO_RAD_ViewCaster;
extern float DEG_1_ViewCaster;

void init_DEG_1_ViewCaster()
{
    DEG_1_ViewCaster = DEG_TO_RAD_ViewCaster;
}
}   // namespace ns_init_DEG_1_ViewCaster

// @f4 0x142a74c30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ViewCaster {
extern unsigned char EmptyIdentifierSC_ViewCaster[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ViewCaster()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ViewCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ViewCaster

// @f4 0x142a74e60
namespace ns_init_bhkConvert_fBS2HkScaleSC_ViewCaster {
extern float fHk2BSScaleSC_ViewCaster;
extern float fBS2HkScaleSC_ViewCaster;

float init_bhkConvert_fBS2HkScaleSC_ViewCaster()
{
    fBS2HkScaleSC_ViewCaster = 1.0f / fHk2BSScaleSC_ViewCaster;
    return 1.0f / fHk2BSScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ViewCaster

// @f4 0x142a74f60
namespace ns_init_fMaxActivateHeadingDiff_G {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS_2;
extern float fMaxActivateHeadingDiff_G_uValue_str;
extern float DEG_180_ViewCaster;
extern unsigned char fMaxActivateHeadingDiff_G[];
void SettingT_INISettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fMaxActivateHeadingDiff_G();

void init_fMaxActivateHeadingDiff_G()
{
    fMaxActivateHeadingDiff_G_uValue_str = DEG_180_ViewCaster;
    int value = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection(DEG_180_ViewCaster);
    SettingT_INISettingCollection_pCollection->vf1(fMaxActivateHeadingDiff_G);
    etMemContextS_2 = value;
    atexit_atonexit(atexit_fMaxActivateHeadingDiff_G);
}
}   // namespace ns_init_fMaxActivateHeadingDiff_G

// @f4 0x142a74fe0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ViewCaster {
extern float DEG_15_ViewCaster;
extern float fMaxAngleToConsiderForwardC_ViewCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ViewCaster()
{
    fMaxAngleToConsiderForwardC_ViewCaster = DEG_15_ViewCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ViewCaster

// @f4 0x142a75000
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster {
extern float DEG_15_ViewCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster = DEG_15_ViewCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster

// @f4 0x142a75020
namespace ns_init_fMinTerminalActivateDotProduct {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS_2;
extern float DEG_TO_RAD_ViewCaster;
extern float fMinTerminalActivateDotProduct_uValue_str;
extern unsigned char fMinTerminalActivateDotProduct_2[];
void SettingT_INISettingCollection_InitCollection();
void atexit_atonexit(void (*)());
float sinf_2(float);
void atexit_fMinTerminalActivateDotProduct();

void init_fMinTerminalActivateDotProduct()
{
    fMinTerminalActivateDotProduct_uValue_str = sinf_2(DEG_TO_RAD_ViewCaster * 3e+01f);
    int value = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->vf1(fMinTerminalActivateDotProduct_2);
    etMemContextS_2 = value;
    atexit_atonexit(atexit_fMinTerminalActivateDotProduct);
}
}   // namespace ns_init_fMinTerminalActivateDotProduct

// @f4 0x142a750b0
namespace ns_init_Movement_Constants_fSmallAngleS_ViewCaster {
extern float DEG_1_ViewCaster;
extern float fSmallAngleS_ViewCaster;

void init_Movement_Constants_fSmallAngleS_ViewCaster()
{
    fSmallAngleS_ViewCaster = DEG_1_ViewCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ViewCaster

// @f4 0x142a750d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ViewCaster {
extern float DEG_1_ViewCaster;
extern float fSmallAngleSpeedS_ViewCaster;

void init_Movement_Constants_fSmallAngleSpeedS_ViewCaster()
{
    fSmallAngleSpeedS_ViewCaster = DEG_1_ViewCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ViewCaster

// @f4 0x142a75280
namespace ns_init_bhkConvert_vBS2HkScaleSC_ViewCaster {
extern float fBS2HkScaleSC_ViewCaster;
extern float vBS2HkScaleSC_ViewCaster;
extern float vBS2HkScaleSC_m128_f32_1_ViewCaster;
extern float vBS2HkScaleSC_m128_f32_2_ViewCaster;

void init_bhkConvert_vBS2HkScaleSC_ViewCaster()
{
	vBS2HkScaleSC_ViewCaster = fBS2HkScaleSC_ViewCaster;
	vBS2HkScaleSC_m128_f32_1_ViewCaster = fBS2HkScaleSC_ViewCaster;
	vBS2HkScaleSC_m128_f32_2_ViewCaster = fBS2HkScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ViewCaster

// @f4 0x142a752b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ViewCaster {
extern float fHk2BSScaleSC_ViewCaster;
extern float vHk2BSScaleSC_ViewCaster;
extern float vHk2BSScaleSC_m128_f32_1_ViewCaster;
extern float vHk2BSScaleSC_m128_f32_2_ViewCaster;

void init_bhkConvert_vHk2BSScaleSC_ViewCaster()
{
	vHk2BSScaleSC_ViewCaster = fHk2BSScaleSC_ViewCaster;
	vHk2BSScaleSC_m128_f32_1_ViewCaster = fHk2BSScaleSC_ViewCaster;
	vHk2BSScaleSC_m128_f32_2_ViewCaster = fHk2BSScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ViewCaster

// @f4 0x142bc6830
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster

// @f4 0x142bc6890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster

// @f4 0x142bc68a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_2

// @f4 0x142bc68b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_3

// @f4 0x142bc68c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_4

// @f4 0x142bc68d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_5

// @f4 0x142bc68e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ViewCaster_6

// @f4 0x142bc6ab0
namespace ns_atexit_fMaxActivateHeadingDiff_G {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxActivateHeadingDiff:Interface".
extern SettingT<INISettingCollection> fMaxActivateHeadingDiff_G;

// Exit-time destructor of the INI setting "fMaxActivateHeadingDiff:Interface".  src: STRING "fMaxActivateHeadingDiff:Interface" (the setting's key)
void DestroyINISetting_fMaxActivateHeadingDiff_Interface()
{
    fMaxActivateHeadingDiff_G.~SettingT();
}
}   // namespace ns_atexit_fMaxActivateHeadingDiff_G

// @f4 0x142bc6af0
namespace ns_atexit_fMinTerminalActivateDotProduct {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinTerminalActivateDotProduct:Gameplay".
extern SettingT<INISettingCollection> fMinTerminalActivateDotProduct_2;

// Exit-time destructor of the INI setting "fMinTerminalActivateDotProduct:Gameplay".  src: STRING "fMinTerminalActivateDotProduct:Gameplay" (the setting's key)
void DestroyINISetting_fMinTerminalActivateDotProduct_Gameplay()
{
    fMinTerminalActivateDotProduct_2.~SettingT();
}
}   // namespace ns_atexit_fMinTerminalActivateDotProduct
