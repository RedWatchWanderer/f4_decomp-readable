// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x140433f90
namespace ns_TESObjectREFR_Events_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectREFR_Events_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3763db3e_ctor

// @f4 0x140433fb0
namespace ns_TESObjectREFR_Events_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectREFR_Events_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectREFR_Events_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3763db3e_operator_call

// @f4 0x140433ff0
namespace ns_TESObjectREFR_Events_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectREFR_Events_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3917b636_ctor

// @f4 0x140434000
namespace ns_TESObjectREFR_Events_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3917b636_operator_call

// @f4 0x140434050
namespace ns_TESObjectREFR_Events_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Events_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_4b841932_operator_call

// @f4 0x1404340a0
namespace ns_REFREventCallbacks_IEventCallback_dtor {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallback).
struct REFREventCallbacks_IEventCallback {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallback (src: RTTI .?AVIEventCallback@REFREventCallbacks@@)
extern const void* const REFREventCallbacks_IEventCallback_vftable[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallback with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallback(REFREventCallbacks_IEventCallback* object)
{
    object->vtable = REFREventCallbacks_IEventCallback_vftable;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_dtor

// @f4 0x1404340c0
namespace ns_REFREventCallbacks_IEventCallback_Save {
// addr: 0x1404340c0
// src: PC_PDB_2019 0x1404340c0
// src: public symbol name, PC_PDB_2019 0x1404340c0

// Saves the callback's event string: a 4-byte length prefix followed by its bytes.

// BSStorageDefs::StreamBuffer
struct LocalStreamBuffer
{
    char* pBufferStart;
    size_t uiBufferSize;
    char* pCurrent;
};

// BSStorage
struct LocalBSStorage
{
    virtual int FUN_slot0() = 0;
    virtual int FUN_slot1() = 0;
    virtual int FUN_slot2() = 0;
    virtual int FUN_slot3() = 0;
    virtual int FUN_slot4() = 0;
    virtual int Write(uint64_t uiSize, const uint8_t* pData) = 0;

    uint64_t unk08;
    LocalStreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    // PrepareStreamBuffer
    int BSStorage_PrepareStreamBuffer(uint64_t uiSize) throw();
    // Write<uint32_t>
    int BSStorage_Write_unsigned_int(uint32_t uiValue) throw();
};

// BSFixedString
struct LocalBSFixedString
{
    // QString
    const char* BSFixedString_QString() const throw();
};

// REFREventCallbacks::IEventCallback
struct LocalIEventCallback
{
    virtual ~LocalIEventCallback();
    virtual void func1() = 0;
    virtual bool Save(LocalBSStorage& arkStorage) const;
    virtual LocalBSFixedString& GetString() const;

    bool REFREventCallbacks_IEventCallback_Save(LocalBSStorage& arkStorage) const throw();
};

bool LocalIEventCallback::REFREventCallbacks_IEventCallback_Save(LocalBSStorage& arkStorage) const throw()
{
    const char* text = GetString().BSFixedString_QString();

    unsigned int length = text ? (unsigned int)strlen(text) : 0;

    int eResult;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer)
    {
        eResult = arkStorage.BSStorage_PrepareStreamBuffer((size_t)length + 4);
        if (eResult == 0)
        {
            LocalStreamBuffer* pBuffer = arkStorage.upStreamBuffer;

            unsigned int slen = text ? (unsigned int)strlen(text) : 0;

            *reinterpret_cast<uint32_t*>(pBuffer->pCurrent) = slen;
            pBuffer->pCurrent += 4;

            if (slen)
            {
                size_t n = slen;
                memcpy_s(pBuffer->pCurrent,
                         pBuffer->pBufferStart + pBuffer->uiBufferSize - pBuffer->pCurrent,
                         text, slen);
                pBuffer->pCurrent += n;
            }
        }
    }
    else
    {
        eResult = arkStorage.BSStorage_Write_unsigned_int(length);
        if (eResult == 0 && length)
            eResult = arkStorage.Write(length, reinterpret_cast<const uint8_t*>(text));
    }

    return eResult == 0;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_Save

// @f4 0x140434350
namespace ns_REFREventCallbacks_IEventCallback_Load {
// Always true (a trivial override).
bool REFREventCallbacks_IEventCallback_Load()
{
    return true;
}
}   // namespace ns_REFREventCallbacks_IEventCallback_Load

// @f4 0x140434360
namespace ns_REFREventCallbacks_IEventCallbackFactory_dtor {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallbackFactory).
struct REFREventCallbacks_IEventCallbackFactory {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallbackFactory (src: RTTI .?AVIEventCallbackFactory@REFREventCallbacks@@)
extern const void* const REFREventCallbacks_IEventCallbackFactory_vftable[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallbackFactory with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallbackFactory(REFREventCallbacks_IEventCallbackFactory* object)
{
    object->vtable = REFREventCallbacks_IEventCallbackFactory_vftable;
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_dtor

// @f4 0x140434380
namespace ns_REFREventCallbacks_IEventCallbackFactory_GetFactory {
// src: PC_PDB_2019 0x140434380 (symbol map: REFREventCallbacks::IEventCallbackFactory::GetFactory(char const*);
//      the factories form a list headed by pHead, compared with _strnicmp over 0x50 characters)

namespace REFREventCallbacks
{
    // src: RTTI
    class IEventCallbackFactory
    {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Slot08();
        virtual const char* GetName() const;
        virtual IEventCallbackFactory* GetNext() const;

        static IEventCallbackFactory* GetFactory(const char* name);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead;

namespace REFREventCallbacks
{
    IEventCallbackFactory* IEventCallbackFactory::GetFactory(const char* name)
    {
        IEventCallbackFactory* result = 0;
        IEventCallbackFactory* factory = pHead;
        while (factory) {
            if (_strnicmp(factory->GetName(), name, 0x50) == 0) {
                result = factory;
                break;
            }
            factory = factory->GetNext();
        }
        return result;
    }
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_GetFactory

// @f4 0x140434400
namespace ns_REFREventCallbacks_IEventCallbackFactory_RegisterFactory {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t count);

namespace REFREventCallbacks
{
    class IEventCallbackFactory
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual const char* GetName() = 0;                              // 0x10
        virtual IEventCallbackFactory* GetNext() = 0;                   // 0x18
        virtual void SetNext(IEventCallbackFactory* apNext) = 0;        // 0x20

    protected:
        static void RegisterFactory(IEventCallbackFactory* apFactory);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead;   // pHead

// src: PC_PDB_2019 0x140434400
void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(IEventCallbackFactory* apFactory)
{
    for (IEventCallbackFactory* it = pHead; it; it = it->GetNext())
    {
        const char* newName = apFactory->GetName();
        if (_strnicmp(it->GetName(), newName, 80) == 0)
            return;
    }
    apFactory->SetNext(pHead);
    pHead = apFactory;
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_RegisterFactory

// @f4 0x140434490
namespace ns_REFREventCallbacks_IEventCallbackFactory_UnregisterFactory {
// An intrusive-list node: the first three virtuals occupy the vtable slots the engine reserves;
// GetNext (slot 3) walks the list and SetNext (slot 4) relinks it.  The call offsets in the
// original routine fix the slots, so the stand-in keeps them explicit.
struct ListNode {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual ListNode* GetNext() = 0;
    virtual void SetNext(ListNode* next) = 0;
};

extern ListNode* pHead;

// REFREventCallbacks_IEventCallbackFactory_UnregisterFactory: unlink target from the intrusive list rooted at pHead.
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(ListNode* target) {
    ListNode* prev = pHead;
    ListNode* cur = prev;
    if (prev == nullptr) return;

    while (cur != nullptr) {
        if (cur == target) {
            if (cur == pHead) {
                pHead = cur->GetNext();
            } else {
                prev->SetNext(cur->GetNext());
            }
            return;
        }
        prev = cur;
        cur = cur->GetNext();
    }
}
}   // namespace ns_REFREventCallbacks_IEventCallbackFactory_UnregisterFactory

// @f4 0x140434510
namespace ns_TESHitEvent_GetTarget {
struct LocalId
{
    uint32_t v;
    LocalId() {}
    LocalId(const LocalId& o) : v(o.v) {}
};

struct Obj
{
    char pad00[0x44];
    LocalId id;        // 0x44
    char pad48[0xe0 - 0x48];
    void* cached;           // 0xe0
    char pade8[0x100 - 0xe8];
    bool enabled;           // 0x100

    void* TESHitEvent_GetTarget();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(LocalId id, void** out);

void* Obj::TESHitEvent_GetTarget()
{
    if (enabled)
    {
        void** slot = &cached;
        if (!*slot)
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(id, slot);
    }
    return cached;
}
}   // namespace ns_TESHitEvent_GetTarget

// @f4 0x140434560
namespace ns_TESHitEvent_GetCause {
struct TESObjectREFR;

// Opaque handle used by the pointer-handle manager. // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int Bits;
};

// TESHitEvent layout up to the hit-data flag. // src: PDB 1.10.155
struct TESHitEvent
{
    char HitDataPrefix[0x40];
    BSPointerHandle HitAggressor; // HitData.hAggressor.iBits
    char HitDataRest[0x9c];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    char Material[8];
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    bool bUsesHitData;
};

// Resolves a pointer handle into a smart pointer. // src: PDB 1.10.155
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* handle, TESObjectREFR** result);

// TESHitEvent::GetCause // src: PDB 1.10.155
TESObjectREFR* TESHitEvent_GetCause(TESHitEvent* thisPtr)
{
    if (thisPtr->bUsesHitData)
    {
        if (thisPtr->spCause == nullptr)
        {
            BSPointerHandle handle;
            handle.Bits = thisPtr->HitAggressor.Bits;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &thisPtr->spCause);
        }
    }
    return thisPtr->spCause;
}
}   // namespace ns_TESHitEvent_GetCause

// @f4 0x1404345b0
namespace ns_TESHitEvent_GetMaterial {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
    uint8_t padd0[0x20];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    unsigned char m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
Object2* BGSMaterialType_GetMaterialFromID(int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* TESHitEvent_GetMaterial(Object* apArg1)
{
    if (apArg1->m100 != 0)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        if ((void*)apArg1->mf0 == (void*)BSFixedString_QEmptyString_empty)
        {
            Object2* result3 = (Object2*)BGSMaterialType_GetMaterialFromID(apArg1->mcc);
            if (result3 != 0)
            {
                BSFixedString_operator_assign(&apArg1->mf0, &result3->m60);
            }
        }
    }
    return &apArg1->mf0;
}
}   // namespace ns_TESHitEvent_GetMaterial

// @f4 0x140434740
namespace ns_TESHitEvent_GetProjectileFormID {
// What the lookup returns: the cached value sits at +0x14.  src: reasoned name
struct LookupResult
{
    uint8_t m_uiUnk00[0x14];
    uint32_t m_uiValue;  // 0x14
};

extern "C" LookupResult* TESObjectWEAP_GetProjectile(void* pSource, void* pKey, void* pContext);

// The object whose cached value this reads.  src: reasoned name
struct CachedValue
{
    uint8_t m_uiUnk000[0x58];
    void* m_pSource;   // 0x58
    void* m_pContext;  // 0x60
    uint8_t m_uiUnk068[0x80 - 0x68];
    void* m_pKey;      // 0x80
    uint8_t m_uiUnk088[0xfc - 0x88];
    uint32_t m_uiCached;  // 0xfc
    bool m_bValid;        // 0x100

    uint32_t GetValue();
};

// Returns the cached value, resolving it once when the object is valid and the
// cache is still empty.  src: reasoned name
uint32_t CachedValue::GetValue()
{
    if (!m_bValid || m_uiCached != 0)
        return m_uiCached;
    if (m_pSource != NULL && m_pKey != NULL)
    {
        LookupResult* pResult = TESObjectWEAP_GetProjectile(m_pSource, m_pKey, m_pContext);
        if (pResult != NULL)
            m_uiCached = pResult->m_uiValue;
    }
    return m_uiCached;
}
}   // namespace ns_TESHitEvent_GetProjectileFormID

// @f4 0x1404347b0
namespace ns_TESObjectREFR_Events_RegisterForEventProcessed {
struct Object;
struct Owner;
Owner* QSource_BGSEventProcessedEvent(Object* object);
void BSTEventSource_BGSEventProcessedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEventProcessed(Object* object)
{
    BSTEventSource_BGSEventProcessedEvent_RegisterSink(QSource_BGSEventProcessedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEventProcessed

// @f4 0x1404347e0
namespace ns_TESObjectREFR_Events_UnregisterForEventProcessed {
struct Object;
struct Owner;
Owner* QSource_BGSEventProcessedEvent(Object* object);
void BSTEventSource_BGSEventProcessedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEventProcessed(Object* object)
{
    BSTEventSource_BGSEventProcessedEvent_UnregisterSink(QSource_BGSEventProcessedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEventProcessed

// @f4 0x140434810
namespace ns_TESObjectREFR_Events_SendEventProcessed {
struct Key {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* QSource_BGSEventProcessedEvent();
void BSTEventSource_BGSEventProcessedEvent_Notify(void* manager, const Key* key);

void TESObjectREFR_Events_SendEventProcessed(uint32_t id, bool value)
{
    Key key;
    key.id = id;
    key.value = value;
    BSTEventSource_BGSEventProcessedEvent_Notify(QSource_BGSEventProcessedEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendEventProcessed

// @f4 0x140434840
namespace ns_TESObjectREFR_Events_RegisterForTerminalMenuItemRun {
struct Object;
struct Owner;
Owner* QSource_TerminalMenuItemRunEvent(Object* object);
void BSTEventSource_TerminalMenuItemRunEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(Object* object)
{
    BSTEventSource_TerminalMenuItemRunEvent_RegisterSink(QSource_TerminalMenuItemRunEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTerminalMenuItemRun

// @f4 0x140434870
namespace ns_TESObjectREFR_Events_UnregisterForTerminalMenuItemRun {
struct Object;
struct Owner;
Owner* QSource_TerminalMenuItemRunEvent(Object* object);
void BSTEventSource_TerminalMenuItemRunEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(Object* object)
{
    BSTEventSource_TerminalMenuItemRunEvent_UnregisterSink(QSource_TerminalMenuItemRunEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTerminalMenuItemRun

// @f4 0x1404348a0
namespace ns_TESObjectREFR_Events_SendTerminalMenuItemRun {
extern "C" void* QSource_TerminalMenuItemRunEvent();
extern "C" void BSTEventSource_TerminalMenuItemRunEvent_Notify(void* self, void* arg);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Arg {
    RefCounted* ptr;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

extern "C" void TESObjectREFR_Events_SendTerminalMenuItemRun(uint32_t a1, uint16_t a2, void* a3, Arg* a4)
{
    RefCounted* obj = a4->ptr;
    Arg local;
    local.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
    }
    local.unk08 = a3;
    local.unk10 = a1;
    local.unk14 = a2;
    void* result = QSource_TerminalMenuItemRunEvent();
    BSTEventSource_TerminalMenuItemRunEvent_Notify(result, &local);
    RefCounted* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTerminalMenuItemRun

// @f4 0x140434900
namespace ns_TESObjectREFR_Events_RegisterForActivate {
struct Object;
struct Owner;
Owner* QSource_TESActivateEvent(Object* object);
void BSTEventSource_TESActivateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActivate(Object* object)
{
    BSTEventSource_TESActivateEvent_RegisterSink(QSource_TESActivateEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForActivate

// @f4 0x140434930
namespace ns_TESObjectREFR_Events_UnregisterForActivate {
struct Object;
struct Owner;
Owner* QSource_TESActivateEvent(Object* object);
void BSTEventSource_TESActivateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActivate(Object* object)
{
    BSTEventSource_TESActivateEvent_UnregisterSink(QSource_TESActivateEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActivate

// @f4 0x140434960
namespace ns_TESObjectREFR_Events_SendActivate {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESActivateEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESActivateEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendActivate(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESActivateEvent_Notify(QSource_TESActivateEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendActivate

// @f4 0x140434a00
namespace ns_TESObjectREFR_Events_RegisterForExitFurniture {
struct Object;
struct Owner;
Owner* QSource_TESExitFurnitureEvent(Object* object);
void BSTEventSource_TESExitFurnitureEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForExitFurniture(Object* object)
{
    BSTEventSource_TESExitFurnitureEvent_RegisterSink(QSource_TESExitFurnitureEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForExitFurniture

// @f4 0x140434a30
namespace ns_TESObjectREFR_Events_UnregisterForExitFurniture {
struct Object;
struct Owner;
Owner* QSource_TESExitFurnitureEvent(Object* object);
void BSTEventSource_TESExitFurnitureEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForExitFurniture(Object* object)
{
    BSTEventSource_TESExitFurnitureEvent_UnregisterSink(QSource_TESExitFurnitureEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForExitFurniture

// @f4 0x140434a60
namespace ns_TESObjectREFR_Events_SendExitFurniture {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESExitFurnitureEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESExitFurnitureEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendExitFurniture(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESExitFurnitureEvent_Notify(QSource_TESExitFurnitureEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendExitFurniture

// @f4 0x140434b00
namespace ns_TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent {
struct Object;
struct Owner;
Owner* QSource_TESActiveEffectApplyRemoveEvent(Object* object);
void BSTEventSource_TESActiveEffectApplyRemoveEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(Object* object)
{
    BSTEventSource_TESActiveEffectApplyRemoveEvent_RegisterSink(QSource_TESActiveEffectApplyRemoveEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent

// @f4 0x140434b30
namespace ns_TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent {
struct Object;
struct Owner;
Owner* QSource_TESActiveEffectApplyRemoveEvent(Object* object);
void BSTEventSource_TESActiveEffectApplyRemoveEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(Object* object)
{
    BSTEventSource_TESActiveEffectApplyRemoveEvent_UnregisterSink(QSource_TESActiveEffectApplyRemoveEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent

// @f4 0x140434b60
namespace ns_TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object8
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
};

struct StackObj20
{
    Object7* m0;
    Object5* m8;
    unsigned short m10;
    unsigned char m12;
};


void* QSource_TESActiveEffectApplyRemoveEvent(Object*, Object3*, unsigned short, unsigned char);
void* BSTEventSource_TESActiveEffectApplyRemoveEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(Object* apArg1, Object3* apArg2, unsigned short apArg3, unsigned char apArg4)
{
    StackObj20 tmp;
    tmp.m0 = (Object7*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object7*)value2;
    tmp.m8 = (Object5*)apArg2->m0;
    void* value4 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value3 = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value4 = value3;
    }
    tmp.m8 = (Object5*)value4;
    tmp.m10 = apArg3;
    tmp.m12 = apArg4;
    void* result = QSource_TESActiveEffectApplyRemoveEvent(apArg1, apArg2, apArg3, apArg4);
    BSTEventSource_TESActiveEffectApplyRemoveEvent_Notify(result, &tmp);
    if (tmp.m8 != 0)
    {
        Object6* sub = (Object6*)&tmp.m8->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    int value13 = -1;
    if (tmp.m0 != 0)
    {
        Object8* sub2 = (Object8*)&tmp.m0->m20;
        value13 = _InterlockedExchangeAdd((long*)&sub2->m8, value13) - 1;
        if ((value13 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent

// @f4 0x140434c10
namespace ns_TESObjectREFR_Events_RegisterForActorLocationChange {
struct Entry;
struct EntryRegistry;

EntryRegistry* QSource_TESActorLocationChangeEvent();
void BSTEventSource_TESActorLocationChangeEvent_RegisterSink(EntryRegistry* registry, Entry* entry);

void TESObjectREFR_Events_RegisterForActorLocationChange(Entry* entry)
{
    BSTEventSource_TESActorLocationChangeEvent_RegisterSink(QSource_TESActorLocationChangeEvent(), entry);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForActorLocationChange

// @f4 0x140434c40
namespace ns_TESObjectREFR_Events_UnregisterForActorLocationChange {
struct Object;
struct Owner;
Owner* QSource_TESActorLocationChangeEvent(Object* object);
void BSTEventSource_TESActorLocationChangeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActorLocationChange(Object* object)
{
    BSTEventSource_TESActorLocationChangeEvent_UnregisterSink(QSource_TESActorLocationChangeEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForActorLocationChange

// @f4 0x140434c70
namespace ns_TESObjectREFR_Events_SendActorLocationChange {
// addr: 0x140434c70
// src: reasoned from the disassembly of the location change dispatch

struct Handle
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj
{
	uint8_t         pad[0x20];
	Handle handle;
};

struct Event
{
	Obj* ref;
	void*          first;
	void*          second;
};

struct TESActorLocationChangeEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESActorLocationChangeEvent>
{
	void Notify(const TESActorLocationChangeEvent& a_event);
};

BSTEventSource<TESActorLocationChangeEvent>* QSource_TESActorLocationChangeEvent();

void TESObjectREFR_Events_SendActorLocationChange(Obj** a_ref, void* a_first, void* a_second)
{
	Event ev;
	Obj* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.first = a_first;
	ev.second = a_second;
	QSource_TESActorLocationChangeEvent()->Notify(reinterpret_cast<const TESActorLocationChangeEvent&>(ev));
	Obj* q = ev.ref;
	if (q)
	{
		Handle* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace ns_TESObjectREFR_Events_SendActorLocationChange

// @f4 0x140434ce0
namespace ns_TESObjectREFR_Events_RegisterForBookRead {
struct Object;
struct Owner;
Owner* QSource_TESBookReadEvent(Object* object);
void BSTEventSource_TESBookReadEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForBookRead(Object* object)
{
    BSTEventSource_TESBookReadEvent_RegisterSink(QSource_TESBookReadEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForBookRead

// @f4 0x140434d10
namespace ns_TESObjectREFR_Events_UnregisterForBookRead {
struct Object;
struct Owner;
Owner* QSource_TESBookReadEvent(Object* object);
void BSTEventSource_TESBookReadEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForBookRead(Object* object)
{
    BSTEventSource_TESBookReadEvent_UnregisterSink(QSource_TESBookReadEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForBookRead

// @f4 0x140434e10
namespace ns_TESObjectREFR_Events_UnregisterForCellAttachDetach {
struct Object;
struct Owner;
Owner* QSource_TESCellAttachDetachEvent(Object* object);
void BSTEventSource_TESCellAttachDetachEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellAttachDetach(Object* object)
{
    BSTEventSource_TESCellAttachDetachEvent_UnregisterSink(QSource_TESCellAttachDetachEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCellAttachDetach

// @f4 0x140434e40
namespace ns_TESObjectREFR_Events_SendCellAttachDetach {
// addr: 0x140434e40
// src: reasoned from the disassembly of the cell attach dispatch

struct Handle
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj
{
	uint8_t          pad[0x20];
	Handle handle;
};

struct Event
{
	Obj* ref;
	uint8_t        attached;
};

struct TESCellAttachDetachEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESCellAttachDetachEvent>
{
	void Notify(const TESCellAttachDetachEvent& a_event);
};

BSTEventSource<TESCellAttachDetachEvent>* QSource_TESCellAttachDetachEvent();

void TESObjectREFR_Events_SendCellAttachDetach(Obj** a_ref, uint8_t a_attached)
{
	Event ev;
	Obj* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.attached = a_attached;
	QSource_TESCellAttachDetachEvent()->Notify(reinterpret_cast<const TESCellAttachDetachEvent&>(ev));
	Obj* q = ev.ref;
	if (q)
	{
		Handle* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace ns_TESObjectREFR_Events_SendCellAttachDetach

// @f4 0x140434f00
namespace ns_TESObjectREFR_Events_UnregisterForCellFullyLoaded {
struct Object;
struct Owner;
Owner* QSource_TESCellFullyLoadedEvent(Object* object);
void BSTEventSource_TESCellFullyLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellFullyLoaded(Object* object)
{
    BSTEventSource_TESCellFullyLoadedEvent_UnregisterSink(QSource_TESCellFullyLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCellFullyLoaded

// @f4 0x140434f30
namespace ns_TESObjectREFR_Events_SendCellFullyLoaded {
void* QSource_TESCellFullyLoadedEvent();
void BSTEventSource_TESCellFullyLoadedEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellFullyLoaded(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESCellFullyLoadedEvent_Notify(QSource_TESCellFullyLoadedEvent(), &pValue);
}
}   // namespace ns_TESObjectREFR_Events_SendCellFullyLoaded

// @f4 0x140434fc0
namespace ns_TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals {
struct Object;
struct Owner;
Owner* QSource_TESCellReadyToApplyDecalsEvent(Object* object);
void BSTEventSource_TESCellReadyToApplyDecalsEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(Object* object)
{
    BSTEventSource_TESCellReadyToApplyDecalsEvent_UnregisterSink(QSource_TESCellReadyToApplyDecalsEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals

// @f4 0x140434ff0
namespace ns_TESObjectREFR_Events_SendCellReadyToApplyDecals {
void* QSource_TESCellReadyToApplyDecalsEvent();
void BSTEventSource_TESCellReadyToApplyDecalsEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellReadyToApplyDecals(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESCellReadyToApplyDecalsEvent_Notify(QSource_TESCellReadyToApplyDecalsEvent(), &pValue);
}
}   // namespace ns_TESObjectREFR_Events_SendCellReadyToApplyDecals

// @f4 0x140435020
namespace ns_TESObjectREFR_Events_RegisterForCombat {
struct Object;
struct Owner;
Owner* QSource_TESCombatEvent(Object* object);
void BSTEventSource_TESCombatEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCombat(Object* object)
{
    BSTEventSource_TESCombatEvent_RegisterSink(QSource_TESCombatEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCombat

// @f4 0x140435050
namespace ns_TESObjectREFR_Events_UnregisterForCombat {
struct Object;
struct Owner;
Owner* QSource_TESCombatEvent(Object* object);
void BSTEventSource_TESCombatEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCombat(Object* object)
{
    BSTEventSource_TESCombatEvent_UnregisterSink(QSource_TESCombatEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCombat

// @f4 0x140435080
namespace ns_TESObjectREFR_Events_SendCombat {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCombatEvent() throw();
void BSTEventSource_TESCombatEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCombat(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    BSTEventSource_TESCombatEvent_Notify(QSource_TESCombatEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCombat

// @f4 0x140435120
namespace ns_TESObjectREFR_Events_RegisterForCommandModeCompleteCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeCompleteCommandEvent(Object* object);
void BSTEventSource_TESCommandModeCompleteCommandEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(Object* object)
{
    BSTEventSource_TESCommandModeCompleteCommandEvent_RegisterSink(QSource_TESCommandModeCompleteCommandEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeCompleteCommand

// @f4 0x140435150
namespace ns_TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeCompleteCommandEvent(Object* object);
void BSTEventSource_TESCommandModeCompleteCommandEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(Object* object)
{
    BSTEventSource_TESCommandModeCompleteCommandEvent_UnregisterSink(QSource_TESCommandModeCompleteCommandEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand

// @f4 0x140435180
namespace ns_TESObjectREFR_Events_SendCommandModeCompleteCommand {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCommandModeCompleteCommandEvent() throw();
void BSTEventSource_TESCommandModeCompleteCommandEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    BSTEventSource_TESCommandModeCompleteCommandEvent_Notify(QSource_TESCommandModeCompleteCommandEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCommandModeCompleteCommand

// @f4 0x140435220
namespace ns_TESObjectREFR_Events_RegisterForCommandModeEnter {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeEnterEvent(Object* object);
void BSTEventSource_TESCommandModeEnterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeEnter(Object* object)
{
    BSTEventSource_TESCommandModeEnterEvent_RegisterSink(QSource_TESCommandModeEnterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeEnter

// @f4 0x140435250
namespace ns_TESObjectREFR_Events_UnregisterForCommandModeEnter {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeEnterEvent(Object* object);
void BSTEventSource_TESCommandModeEnterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeEnter(Object* object)
{
    BSTEventSource_TESCommandModeEnterEvent_UnregisterSink(QSource_TESCommandModeEnterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCommandModeEnter

// @f4 0x1404352e0
namespace ns_TESObjectREFR_Events_RegisterForCommandModeExit {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeExitEvent(Object* object);
void BSTEventSource_TESCommandModeExitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeExit(Object* object)
{
    BSTEventSource_TESCommandModeExitEvent_RegisterSink(QSource_TESCommandModeExitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeExit

// @f4 0x140435310
namespace ns_TESObjectREFR_Events_UnregisterForCommandModeExit {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeExitEvent(Object* object);
void BSTEventSource_TESCommandModeExitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeExit(Object* object)
{
    BSTEventSource_TESCommandModeExitEvent_UnregisterSink(QSource_TESCommandModeExitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCommandModeExit

// @f4 0x1404353a0
namespace ns_TESObjectREFR_Events_RegisterForCommandModeGiveCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeGiveCommandEvent(Object* object);
void BSTEventSource_TESCommandModeGiveCommandEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeGiveCommand(Object* object)
{
    BSTEventSource_TESCommandModeGiveCommandEvent_RegisterSink(QSource_TESCommandModeGiveCommandEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForCommandModeGiveCommand

// @f4 0x1404353d0
namespace ns_TESObjectREFR_Events_UnregisterForCommandModeGiveCommand {
struct Object;
struct Owner;
Owner* QSource_TESCommandModeGiveCommandEvent(Object* object);
void BSTEventSource_TESCommandModeGiveCommandEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(Object* object)
{
    BSTEventSource_TESCommandModeGiveCommandEvent_UnregisterSink(QSource_TESCommandModeGiveCommandEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForCommandModeGiveCommand

// @f4 0x140435400
namespace ns_TESObjectREFR_Events_SendCommandModeGiveCommand {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESCommandModeGiveCommandEvent() throw();
void BSTEventSource_TESCommandModeGiveCommandEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    BSTEventSource_TESCommandModeGiveCommandEvent_Notify(QSource_TESCommandModeGiveCommandEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendCommandModeGiveCommand

// @f4 0x1404354a0
namespace ns_TESObjectREFR_Events_RegisterForContainerChanged {
struct Object;
struct Owner;
Owner* QSource_TESContainerChangedEvent(Object* object);
void BSTEventSource_TESContainerChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForContainerChanged(Object* object)
{
    BSTEventSource_TESContainerChangedEvent_RegisterSink(QSource_TESContainerChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForContainerChanged

// @f4 0x1404354d0
namespace ns_TESObjectREFR_Events_UnregisterForContainerChanged {
struct Object;
struct Owner;
Owner* QSource_TESContainerChangedEvent(Object* object);
void BSTEventSource_TESContainerChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForContainerChanged(Object* object)
{
    BSTEventSource_TESContainerChangedEvent_UnregisterSink(QSource_TESContainerChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForContainerChanged

// @f4 0x140435500
namespace ns_TESObjectREFR_Events_SendContainerChanged {
extern "C" void* QSource_TESContainerChangedEvent();
extern "C" void BSTEventSource_TESContainerChangedEvent_Notify(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendContainerChanged(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint16_t f)
{
    struct {
        uint32_t p0;
        uint32_t p1;
        uint32_t p2;
        uint32_t p3;
        uint32_t p4;
        uint16_t p5;
    } params;
    params.p0 = a;
    params.p1 = b;
    params.p2 = c;
    params.p3 = d;
    params.p4 = e;
    params.p5 = f;
    void* obj = QSource_TESContainerChangedEvent();
    BSTEventSource_TESContainerChangedEvent_Notify(obj, &params);
}
}   // namespace ns_TESObjectREFR_Events_SendContainerChanged

// @f4 0x140435550
namespace ns_TESObjectREFR_Events_RegisterForLocationLoaded {
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationLoaded(Object* object)
{
    BSTEventSource_BGSLocationLoadedEvent_RegisterSink(QSource_BGSLocationLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLocationLoaded

// @f4 0x140435580
namespace ns_TESObjectREFR_Events_UnregisterForLocationLoaded {
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationLoaded(Object* object)
{
    BSTEventSource_BGSLocationLoadedEvent_UnregisterSink(QSource_BGSLocationLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLocationLoaded

// @f4 0x1404355b0
namespace ns_TESObjectREFR_Events_SendLocationLoaded {
struct Object;
struct Owner;
Owner* QSource_BGSLocationLoadedEvent(Object* object);
void BSTEventSource_BGSLocationLoadedEvent_Notify(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_SendLocationLoaded(Object* object)
{
    BSTEventSource_BGSLocationLoadedEvent_Notify(QSource_BGSLocationLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_SendLocationLoaded

// @f4 0x1404355e0
namespace ns_TESObjectREFR_Events_RegisterForDeferredKill {
struct Object;
struct Owner;
Owner* QSource_TESDeferredKillEvent(Object* object);
void BSTEventSource_TESDeferredKillEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeferredKill(Object* object)
{
    BSTEventSource_TESDeferredKillEvent_RegisterSink(QSource_TESDeferredKillEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDeferredKill

// @f4 0x140435610
namespace ns_TESObjectREFR_Events_UnregisterForDeferredKill {
struct Object;
struct Owner;
Owner* QSource_TESDeferredKillEvent(Object* object);
void BSTEventSource_TESDeferredKillEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeferredKill(Object* object)
{
    BSTEventSource_TESDeferredKillEvent_UnregisterSink(QSource_TESDeferredKillEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForDeferredKill

// @f4 0x140435640
namespace ns_TESObjectREFR_Events_SendDeferredKill {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESDeferredKillEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESDeferredKillEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendDeferredKill(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESDeferredKillEvent_Notify(QSource_TESDeferredKillEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendDeferredKill

// @f4 0x1404356e0
namespace ns_TESObjectREFR_Events_RegisterForDeath {
struct Object;
struct Owner;
Owner* QSource_TESDeathEvent(Object* object);
void BSTEventSource_TESDeathEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeath(Object* object)
{
    BSTEventSource_TESDeathEvent_RegisterSink(QSource_TESDeathEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDeath

// @f4 0x140435710
namespace ns_TESObjectREFR_Events_UnregisterForDeath {
struct Object;
struct Owner;
Owner* QSource_TESDeathEvent(Object* object);
void BSTEventSource_TESDeathEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeath(Object* object)
{
    BSTEventSource_TESDeathEvent_UnregisterSink(QSource_TESDeathEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForDeath

// @f4 0x140435740
namespace ns_TESObjectREFR_Events_SendDeath {
struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESDeathEvent {
    NiPointer<TESObjectREFR> spActorDying;
    NiPointer<TESObjectREFR> spActorKiller;
    bool bDead;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESDeathEvent>* QSource_TESDeathEvent() throw();

namespace TESObjectREFR_Events {
void SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller);
}

// src: PC_PDB_2019 0x140435740
void TESObjectREFR_Events::SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent evn = { ahActorDying, ahActorKiller, true };
    QSource_TESDeathEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendDeath

// @f4 0x1404357e0
namespace ns_TESObjectREFR_Events_SendDying {
struct TESObjectREFR;

// BSHandleRefObject, the reference-counted handle base of TESObjectREFR.  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}   // 00
    virtual void DeleteThis() {}      // 08
    uint32_t m_uiRefCount;            // 08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;  // +0x20
};

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;  // 00
};

// TESDeathEvent  // src: PDB 1.10.155
struct TESDeathEvent
{
    NiPointer<TESObjectREFR> hActorDying;   // 00
    NiPointer<TESObjectREFR> hActorKiller;  // 08
    bool bDead;                             // 10
};

struct BSTEventSourceTESDeathEvent;

extern BSTEventSourceTESDeathEvent* QSource_TESDeathEvent();
extern void BSTEventSource_TESDeathEvent_Notify(BSTEventSourceTESDeathEvent* apSource, const TESDeathEvent* apEvent);

// src: PC_PDB_2019 0x1404357e0
namespace TESObjectREFR_Events
{
void SendDying(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent arEvent;

    TESObjectREFR* pDying = ahActorDying.m_pObject;
    arEvent.hActorDying.m_pObject = pDying;
    if (pDying != nullptr)
        pDying->handleRefObject.IncRefCount();
    arEvent.hActorDying.m_pObject = pDying;

    TESObjectREFR* pKiller = ahActorKiller.m_pObject;
    arEvent.hActorKiller.m_pObject = pKiller;
    if (pKiller != nullptr)
        pKiller->handleRefObject.IncRefCount();
    arEvent.hActorKiller.m_pObject = pKiller;

    // The reference counter increments are full memory barriers, so the event's pointers are
    // written again afterwards to leave them in memory for the notify call.
    arEvent.bDead = false;

    BSTEventSource_TESDeathEvent_Notify(QSource_TESDeathEvent(), &arEvent);

    if (arEvent.hActorKiller.m_pObject != nullptr)
        arEvent.hActorKiller.m_pObject->handleRefObject.DecRefCount();

    if (arEvent.hActorDying.m_pObject != nullptr)
        arEvent.hActorDying.m_pObject->handleRefObject.DecRefCount();
}
}  // namespace TESObjectREFR_Events
}   // namespace ns_TESObjectREFR_Events_SendDying

// @f4 0x140435880
namespace ns_TESObjectREFR_Events_RegisterForDestructionStageChanged {
struct Object;
struct Owner;
Owner* QSource_TESDestructionStageChangedEvent(Object* object);
void BSTEventSource_TESDestructionStageChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDestructionStageChanged(Object* object)
{
    BSTEventSource_TESDestructionStageChangedEvent_RegisterSink(QSource_TESDestructionStageChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForDestructionStageChanged

// @f4 0x1404358b0
namespace ns_TESObjectREFR_Events_UnregisterForDestructionStageChanged {
struct Object;
struct Owner;
Owner* QSource_TESDestructionStageChangedEvent(Object* object);
void BSTEventSource_TESDestructionStageChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(Object* object)
{
    BSTEventSource_TESDestructionStageChangedEvent_UnregisterSink(QSource_TESDestructionStageChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForDestructionStageChanged

// @f4 0x1404358e0
namespace ns_TESObjectREFR_Events_SendDestructionStageChanged {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_TESDestructionStageChangedEvent(Object*, int, int);
void* BSTEventSource_TESDestructionStageChangedEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendDestructionStageChanged(Object* apArg1, int apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = apArg2;
    tmp.mc = apArg3;
    void* result = QSource_TESDestructionStageChangedEvent(apArg1, apArg2, apArg3);
    BSTEventSource_TESDestructionStageChangedEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4* sub = (Object4*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendDestructionStageChanged

// @f4 0x140435950
namespace ns_TESObjectREFR_Events_RegisterForEnterBleedout {
struct Object;
struct Owner;
Owner* QSource_TESEnterBleedoutEvent(Object* object);
void BSTEventSource_TESEnterBleedoutEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterBleedout(Object* object)
{
    BSTEventSource_TESEnterBleedoutEvent_RegisterSink(QSource_TESEnterBleedoutEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEnterBleedout

// @f4 0x140435980
namespace ns_TESObjectREFR_Events_UnregisterForEnterBleedout {
struct Object;
struct Owner;
Owner* QSource_TESEnterBleedoutEvent(Object* object);
void BSTEventSource_TESEnterBleedoutEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterBleedout(Object* object)
{
    BSTEventSource_TESEnterBleedoutEvent_UnregisterSink(QSource_TESEnterBleedoutEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEnterBleedout

// @f4 0x140435a10
namespace ns_TESObjectREFR_Events_RegisterForEnterSneaking {
struct Object;
struct Owner;
Owner* QSource_TESEnterSneakingEvent(Object* object);
void BSTEventSource_TESEnterSneakingEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterSneaking(Object* object)
{
    BSTEventSource_TESEnterSneakingEvent_RegisterSink(QSource_TESEnterSneakingEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEnterSneaking

// @f4 0x140435a40
namespace ns_TESObjectREFR_Events_UnregisterForEnterSneaking {
struct Object;
struct Owner;
Owner* QSource_TESEnterSneakingEvent(Object* object);
void BSTEventSource_TESEnterSneakingEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterSneaking(Object* object)
{
    BSTEventSource_TESEnterSneakingEvent_UnregisterSink(QSource_TESEnterSneakingEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEnterSneaking

// @f4 0x140435ad0
namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStart {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStartEvent(Object* object);
void BSTEventSource_TESEscortWaitStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStart(Object* object)
{
    BSTEventSource_TESEscortWaitStartEvent_RegisterSink(QSource_TESEscortWaitStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStart

// @f4 0x140435b00
namespace ns_TESObjectREFR_Events_UnregisterForEscortWaitStart {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStartEvent(Object* object);
void BSTEventSource_TESEscortWaitStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStart(Object* object)
{
    BSTEventSource_TESEscortWaitStartEvent_UnregisterSink(QSource_TESEscortWaitStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEscortWaitStart

// @f4 0x140435b90
namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStop {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStopEvent(Object* object);
void BSTEventSource_TESEscortWaitStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStop(Object* object)
{
    BSTEventSource_TESEscortWaitStopEvent_RegisterSink(QSource_TESEscortWaitStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEscortWaitStop

// @f4 0x140435bc0
namespace ns_TESObjectREFR_Events_UnregisterForEscortWaitStop {
struct Object;
struct Owner;
Owner* QSource_TESEscortWaitStopEvent(Object* object);
void BSTEventSource_TESEscortWaitStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStop(Object* object)
{
    BSTEventSource_TESEscortWaitStopEvent_UnregisterSink(QSource_TESEscortWaitStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEscortWaitStop

// @f4 0x140435c50
namespace ns_TESObjectREFR_Events_RegisterForEquip {
struct Object;
struct Owner;
Owner* QSource_TESEquipEvent(Object* object);
void BSTEventSource_TESEquipEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEquip(Object* object)
{
    BSTEventSource_TESEquipEvent_RegisterSink(QSource_TESEquipEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForEquip

// @f4 0x140435c80
namespace ns_TESObjectREFR_Events_UnregisterForEquip {
struct Object;
struct Owner;
Owner* QSource_TESEquipEvent(Object* object);
void BSTEventSource_TESEquipEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEquip(Object* object)
{
    BSTEventSource_TESEquipEvent_UnregisterSink(QSource_TESEquipEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForEquip

// @f4 0x140435cb0
namespace ns_TESObjectREFR_Events_SendEquip {
extern "C" void* QSource_TESEquipEvent();
extern "C" void BSTEventSource_TESEquipEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Locals {
    void* ptr;
    uint32_t a2;
    uint32_t a4;
    uint16_t a3;
    uint8_t a5;
};

extern "C" void TESObjectREFR_Events_SendEquip(Cls* self, uint32_t a2, uint16_t a3, uint32_t a4, uint8_t a5)
{
    void* rax = self->unk00;
    Locals loc;
    loc.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&static_cast<Obj*>(rax)->refCount);
    }
    loc.ptr = rax;
    loc.a2 = a2;
    loc.a4 = a4;
    loc.a3 = a3;
    loc.a5 = a5;
    void* r = QSource_TESEquipEvent();
    BSTEventSource_TESEquipEvent_Notify(r, &loc);
    void* rcx = loc.ptr;
    if (rcx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendEquip

// @f4 0x140435d30
namespace ns_TESObjectREFR_Events_RegisterForFormDeleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESFormDeleteEvent(Object* object);
void BSTEventSource_TESFormDeleteEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormDeleteEvent(Object* object)
{
    BSTEventSource_TESFormDeleteEvent_RegisterSink(QSource_TESFormDeleteEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForFormDeleteEvent

// @f4 0x140435d60
namespace ns_TESObjectREFR_Events_UnregisterForFormDeleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESFormDeleteEvent(Object* object);
void BSTEventSource_TESFormDeleteEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormDeleteEvent(Object* object)
{
    BSTEventSource_TESFormDeleteEvent_UnregisterSink(QSource_TESFormDeleteEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForFormDeleteEvent

// @f4 0x140435d90
namespace ns_TESObjectREFR_Events_RegisterForFormIDRemap {
struct Object;
struct Owner;
Owner* QSource_TESFormIDRemapEvent(Object* object);
void BSTEventSource_TESFormIDRemapEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormIDRemap(Object* object)
{
    BSTEventSource_TESFormIDRemapEvent_RegisterSink(QSource_TESFormIDRemapEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForFormIDRemap

// @f4 0x140435dc0
namespace ns_TESObjectREFR_Events_UnregisterForFormIDRemap {
struct Object;
struct Owner;
Owner* QSource_TESFormIDRemapEvent(Object* object);
void BSTEventSource_TESFormIDRemapEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormIDRemap(Object* object)
{
    BSTEventSource_TESFormIDRemapEvent_UnregisterSink(QSource_TESFormIDRemapEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForFormIDRemap

// @f4 0x140435df0
namespace ns_TESObjectREFR_Events_SendFormIDRemapEvent {
struct Key {
    uint32_t id;     // 00
    uint32_t value;        // 04
};
// Get the manager.
void* QSource_TESFormIDRemapEvent();
void BSTEventSource_TESFormIDRemapEvent_Notify(void* manager, const Key* key);

void TESObjectREFR_Events_SendFormIDRemapEvent(uint32_t id, uint32_t value)
{
    Key key;
    key.id = id;
    key.value = value;
    BSTEventSource_TESFormIDRemapEvent_Notify(QSource_TESFormIDRemapEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendFormIDRemapEvent

// @f4 0x140435e20
namespace ns_TESObjectREFR_Events_SendFormDeleteEvent {
void* QSource_TESFormDeleteEvent();
void BSTEventSource_TESFormDeleteEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendFormDeleteEvent(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESFormDeleteEvent_Notify(QSource_TESFormDeleteEvent(), &iValue);
}
}   // namespace ns_TESObjectREFR_Events_SendFormDeleteEvent

// @f4 0x140435e50
namespace ns_TESObjectREFR_Events_RegisterForFurniture {
struct Object;
struct Owner;
Owner* QSource_TESFurnitureEvent(Object* object);
void BSTEventSource_TESFurnitureEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFurniture(Object* object)
{
    BSTEventSource_TESFurnitureEvent_RegisterSink(QSource_TESFurnitureEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForFurniture

// @f4 0x140435e80
namespace ns_TESObjectREFR_Events_UnregisterForFurniture {
struct Object;
struct Owner;
Owner* QSource_TESFurnitureEvent(Object* object);
void BSTEventSource_TESFurnitureEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFurniture(Object* object)
{
    BSTEventSource_TESFurnitureEvent_UnregisterSink(QSource_TESFurnitureEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForFurniture

// @f4 0x140435eb0
namespace ns_TESObjectREFR_Events_SendFurniture {
struct EventSource;

class ReferenceHandle
{
public:
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long count;

    void Acquire()
    {
        _InterlockedIncrement(&count);
    }

    void Release()
    {
        if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    void* vtable;
    uintptr_t formData08;
    uintptr_t formData10;
    uintptr_t formData18;
    ReferenceHandle handle;
};

struct ReferencePointer
{
    Reference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(reference);
    }

    void Attach(Reference* object)
    {
        if (object)
            object->handle.Acquire();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceEvent
{
    ReferencePointer source;
    ReferencePointer target;
    uint32_t eventFlags;
};

EventSource* QSource_TESFurnitureEvent();
void BSTEventSource_TESFurnitureEvent_Notify(EventSource* events, const ReferenceEvent& event);

void TESObjectREFR_Events_SendFurniture(const ReferencePointer& source, const ReferencePointer& target, uint32_t eventFlags)
{
    ReferenceEvent event = {source, target, eventFlags};

    BSTEventSource_TESFurnitureEvent_Notify(QSource_TESFurnitureEvent(), event);

    event.target.Release();
    event.source.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendFurniture

// @f4 0x140435f50
namespace ns_TESObjectREFR_Events_RegisterForGrabReleaseEvent {
struct Object;
struct Owner;
Owner* QSource_TESGrabReleaseEvent(Object* object);
void BSTEventSource_TESGrabReleaseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForGrabReleaseEvent(Object* object)
{
    BSTEventSource_TESGrabReleaseEvent_RegisterSink(QSource_TESGrabReleaseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForGrabReleaseEvent

// @f4 0x140435f80
namespace ns_TESObjectREFR_Events_UnregisterForGrabReleaseEvent {
struct Object;
struct Owner;
Owner* QSource_TESGrabReleaseEvent(Object* object);
void BSTEventSource_TESGrabReleaseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForGrabReleaseEvent(Object* object)
{
    BSTEventSource_TESGrabReleaseEvent_UnregisterSink(QSource_TESGrabReleaseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForGrabReleaseEvent

// @f4 0x140435fb0
namespace ns_TESObjectREFR_Events_SendGrabReleaseEvent {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    long countAndFlags;
};

struct ObjectReference
{
    void* vtable;
    void* baseForm;
    void* extraData;
    uint64_t state;
    ReferenceCount references;
};

struct ReferencePointer
{
    ObjectReference* object;

    explicit ReferencePointer(ObjectReference* reference) : object(reference)
    {
        Attach(reference);
    }

    void Attach(ObjectReference* reference)
    {
        if (reference)
        {
            _InterlockedIncrement(&reference->references.countAndFlags);
        }
        object = reference;
    }

    void Release()
    {
        if (object)
        {
            ReferenceCount& references = object->references;
            if ((_InterlockedDecrement(&references.countAndFlags) & 0x3ff) == 0)
            {
                references.DeleteThis();
            }
        }
    }
};

struct ReferenceRequest
{
    ReferencePointer reference;
    bool enabled;

    ReferenceRequest(ObjectReference* object, bool enabled)
        : reference(object), enabled(enabled) {}
};

struct ReferenceController;
ReferenceController* QSource_TESGrabReleaseEvent(ReferencePointer* reference);
void BSTEventSource_TESGrabReleaseEvent_Notify(ReferenceController* controller, ReferenceRequest* request);

void TESObjectREFR_Events_SendGrabReleaseEvent(ReferencePointer* reference, bool enabled)
{
    ReferenceRequest request(reference->object, enabled);
    BSTEventSource_TESGrabReleaseEvent_Notify(QSource_TESGrabReleaseEvent(reference), &request);
    request.reference.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendGrabReleaseEvent

// @f4 0x140436010
namespace ns_TESObjectREFR_Events_RegisterForHit {
struct Object;
struct Owner;
Owner* QSource_TESHitEvent(Object* object);
void BSTEventSource_TESHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHit(Object* object)
{
    BSTEventSource_TESHitEvent_RegisterSink(QSource_TESHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForHit

// @f4 0x140436040
namespace ns_TESObjectREFR_Events_UnregisterForHit {
struct Object;
struct Owner;
Owner* QSource_TESHitEvent(Object* object);
void BSTEventSource_TESHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHit(Object* object)
{
    BSTEventSource_TESHitEvent_UnregisterSink(QSource_TESHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHit

// @f4 0x140436070
namespace ns_TESObjectREFR_Events_SendHit_NiPointer {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

__int64 QSource_TESHitEvent();
void BSTEventSource_TESHitEvent_Notify(__int64, __int64);
void HitData_ctor(__int64);
void HitData_dtor(__int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);

void TESObjectREFR_Events_SendHit(__int64 a0, __int64 a1, int a2, int a3, __int64 a4)
{
    struct { __int64 q[33]; } lframe;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned int v1087;
    __int64 v1088;
    __int64 v1102;
    __int64 v1103;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1120;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v_l8;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    __int64 t16;
    unsigned int t18;
    __int64 t22;
    unsigned int t24;
    __int64 v_w_rsp;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)((__int64)&lframe);
    v1007 = (unsigned int)((unsigned int)(a3));
    v1008 = (unsigned int)((unsigned int)(a2));
    v1009 = (__int64)((__int64)(a1));
    HitData_ctor((__int64)(v1006));
    v1023 = (__int64)(*(__int64*)((char*)(v1005)));
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    if (v1023 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1023) + 40));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    v1024 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    if (v1024 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1024) + 40));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1025 = (__int64)((__int64)(a4));
    v1026 = (__int64)((__int64)&lframe + (__int64)240);
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    BSFixedString_ctor_2((__int64)(v1026), (__int64)(v1025));
    *(int*)((char*)((__int64)&lframe) + 248) = (int)(v1008);
    *(int*)((char*)((__int64)&lframe) + 252) = (int)(v1007);
    *(unsigned char*)((char*)((__int64)&lframe) + 256) = (unsigned char)((unsigned char)0);
    v1044 = (__int64)QSource_TESHitEvent();
    v1053 = (__int64)((__int64)&lframe);
    v1054 = (__int64)(v1044);
    BSTEventSource_TESHitEvent_Notify((__int64)(v1054), (__int64)(v1053));
    v1068 = (__int64)((__int64)&lframe + (__int64)240);
    BSFixedString_dtor((__int64)(v1068));
    v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 232));
    v1083 = (unsigned int)((int)(-1));
    if (v1082 != (__int64)0) {
        v1084 = (__int64)(v1082 + (__int64)32);
        v1085 = (unsigned int)(v1083);
        t16 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        v1087 = (int)_InterlockedDecrement((long*)(t16));
        t18 = (unsigned int)(v1087 & (unsigned int)1023);
        if (t18 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc0*)(v1084))->s1();
        }
    }
    v1102 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 224));
    if (v1102 != (__int64)0) {
        v1103 = (__int64)(v1102 + (__int64)32);
        t22 = (__int64)((__int64)&*(int*)((char*)(v1103) + 8));
        v1105 = (int)_InterlockedDecrement((long*)(t22));
        t24 = (unsigned int)(v1105 & (unsigned int)1023);
        if (t24 == (unsigned int)0) {
            v1106 = (__int64)(*(__int64*)((char*)(v1103)));
            ((vc1*)(v1103))->s1();
        }
    }
    v1120 = (__int64)((__int64)&lframe);
    HitData_dtor((__int64)(v1120));
    v1134 = (__int64)((__int64)&v_l8);
    v1135 = (__int64)(*(__int64*)((char*)(v1134) + 16));
    v1136 = (__int64)(*(__int64*)((char*)(v1134) + 24));
    v1137 = (__int64)(*(__int64*)((char*)(v1134) + 32));
    v_w_rsp = (__int64)(v1134);
    return;
}
}   // namespace ns_TESObjectREFR_Events_SendHit_NiPointer

// @f4 0x140436270
namespace ns_TESObjectREFR_Events_RegisterForHolotapeChatter {
struct Object;
struct Owner;
Owner* QSource_HolotapeChatterEvent(Object* object);
void BSTEventSource_HolotapeChatterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapeChatter(Object* object)
{
    BSTEventSource_HolotapeChatterEvent_RegisterSink(QSource_HolotapeChatterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForHolotapeChatter

// @f4 0x1404362a0
namespace ns_TESObjectREFR_Events_UnregisterForHolotapeChatter {
struct Object;
struct Owner;
Owner* QSource_HolotapeChatterEvent(Object* object);
void BSTEventSource_HolotapeChatterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapeChatter(Object* object)
{
    BSTEventSource_HolotapeChatterEvent_UnregisterSink(QSource_HolotapeChatterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHolotapeChatter

// @f4 0x1404362d0
namespace ns_TESObjectREFR_Events_SendHolotapeChatter {
struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* data;
};

struct HolotapeChatterEvent {
    NiPointer<TESObjectREFR> spRef;      // 0x00
    BSFixedString sChatter;              // 0x08
    float fNumericData;                  // 0x10
    NiPointer<TESObjectREFR> spTapeRef;  // 0x18
    uint32_t uiTapeBaseID;               // 0x20
    uint16_t usTapeUniqueID;             // 0x24
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

struct HolotapeChatterEventSource;
BSTEventSource<HolotapeChatterEvent>* QSource_HolotapeChatterEvent() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404362d0
void SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData);
}

void TESObjectREFR_Events::SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData)
{
    HolotapeChatterEvent evn = { aspRef, BSFixedString(apChatter), afNumericData, aspTapeRef, auiTapeBaseID, ausTapeUniqueID };
    QSource_HolotapeChatterEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendHolotapeChatter

// @f4 0x1404363c0
namespace ns_TESObjectREFR_Events_RegisterForHolotapePlay {
struct Object;
struct Owner;
Owner* QSource_HolotapePlayEvent(Object* object);
void BSTEventSource_HolotapePlayEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapePlay(Object* object)
{
    BSTEventSource_HolotapePlayEvent_RegisterSink(QSource_HolotapePlayEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForHolotapePlay

// @f4 0x1404363f0
namespace ns_TESObjectREFR_Events_UnregisterForHolotapePlay {
struct Object;
struct Owner;
Owner* QSource_HolotapePlayEvent(Object* object);
void BSTEventSource_HolotapePlayEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapePlay(Object* object)
{
    BSTEventSource_HolotapePlayEvent_UnregisterSink(QSource_HolotapePlayEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForHolotapePlay

// @f4 0x140436420
namespace ns_TESObjectREFR_Events_SendHolotapePlay {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;
};

struct ReferencePtr
{
    ObjectReference* reference;

    void Acquire(ObjectReference* object)
    {
        reference = object;
        if (reference)
            reference->handle.Acquire();
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceRequest
{
    ReferencePtr firstObject;
    ReferencePtr secondObject;
    uint32_t eventId;
    uint16_t eventFlags;
};

struct EventDispatcher;
EventDispatcher* QSource_HolotapePlayEvent();
void BSTEventSource_HolotapePlayEvent_Notify(EventDispatcher* dispatcher, const ReferenceRequest* request);

void TESObjectREFR_Events_SendHolotapePlay(ObjectReference* firstObject, ObjectReference* secondObject,
                   uint32_t eventId, uint16_t eventFlags)
{
    ReferenceRequest request;
    request.firstObject.Acquire(firstObject);
    request.secondObject.Acquire(secondObject);
    request.eventId = eventId;
    request.eventFlags = eventFlags;
    BSTEventSource_HolotapePlayEvent_Notify(QSource_HolotapePlayEvent(), &request);
    request.secondObject.Release();
    request.firstObject.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendHolotapePlay

// @f4 0x1404364c0
namespace ns_TESObjectREFR_Events_RegisterForWNPCTransfer {
struct Object;
struct Owner;
Owner* QSource_WorkshopNPCTransferEvent(Object* object);
void BSTEventSource_WorkshopNPCTransferEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWNPCTransfer(Object* object)
{
    BSTEventSource_WorkshopNPCTransferEvent_RegisterSink(QSource_WorkshopNPCTransferEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForWNPCTransfer

// @f4 0x1404364f0
namespace ns_TESObjectREFR_Events_UnregisterForWNPCTransfer {
struct Object;
struct Owner;
Owner* QSource_WorkshopNPCTransferEvent(Object* object);
void BSTEventSource_WorkshopNPCTransferEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWNPCTransfer(Object* object)
{
    BSTEventSource_WorkshopNPCTransferEvent_UnregisterSink(QSource_WorkshopNPCTransferEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWNPCTransfer

// @f4 0x140436520
namespace ns_TESObjectREFR_Events_SendWNPCTransferEvent {
// Returns the shared task queue.  src: reasoned name
void* QSource_WorkshopNPCTransferEvent();

// Submits the job through the queue with its packed argument block.  src: reasoned name
void BSTEventSource_WorkshopNPCTransferEvent_Notify(void* queue, void* arguments);

// Reference counter shared by the payload objects.  src: reasoned name
struct ControlBlock {
    void** vtable;          // +0
    volatile long count;    // +8
};

// Reference-counted payload handed to the queue.  src: reasoned name
struct Payload {
    char pad000[0x20];
    ControlBlock control;   // +0x20
};

// Job argument block.  src: reasoned name
struct JobArguments {
    Payload* object;        // +0
    void* first;            // +8
    void* second;           // +0x10
};

// Submits the job and releases the payload reference.  src: reasoned name
void TESObjectREFR_Events_SendWNPCTransferEvent(JobArguments* job, void* first, void* second)
{
    Payload* object = (Payload*)*(void**)job;

    JobArguments arguments;
    arguments.object = object;
    if (object)
        _InterlockedIncrement(&object->control.count);
    arguments.object = object;
    arguments.first = first;
    arguments.second = second;

    BSTEventSource_WorkshopNPCTransferEvent_Notify(QSource_WorkshopNPCTransferEvent(), &arguments);

    Payload* submitted = arguments.object;
    if (submitted) {
        ControlBlock* control = &submitted->control;
        long count = _InterlockedExchangeAdd(&control->count, -1) - 1;
        if ((count & 0x3ff) == 0)
            ((void (*)(ControlBlock*))control->vtable[1])(control);
    }
}
}   // namespace ns_TESObjectREFR_Events_SendWNPCTransferEvent

// @f4 0x140436590
namespace ns_TESObjectREFR_Events_RegisterForInitScript {
struct Object;
struct Owner;
Owner* QSource_TESInitScriptEvent(Object* object);
void BSTEventSource_TESInitScriptEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForInitScript(Object* object)
{
    BSTEventSource_TESInitScriptEvent_RegisterSink(QSource_TESInitScriptEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForInitScript

// @f4 0x1404365c0
namespace ns_TESObjectREFR_Events_UnregisterForInitScript {
struct Object;
struct Owner;
Owner* QSource_TESInitScriptEvent(Object* object);
void BSTEventSource_TESInitScriptEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForInitScript(Object* object)
{
    BSTEventSource_TESInitScriptEvent_UnregisterSink(QSource_TESInitScriptEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForInitScript

// @f4 0x140436650
namespace ns_TESObjectREFR_Events_RegisterForLocationCleared {
struct Object;
struct Owner;
Owner* QSource_TESLocationClearedEvent(Object* object);
void BSTEventSource_TESLocationClearedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationCleared(Object* object)
{
    BSTEventSource_TESLocationClearedEvent_RegisterSink(QSource_TESLocationClearedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLocationCleared

// @f4 0x140436680
namespace ns_TESObjectREFR_Events_UnregisterForLocationCleared {
struct Object;
struct Owner;
Owner* QSource_TESLocationClearedEvent(Object* object);
void BSTEventSource_TESLocationClearedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationCleared(Object* object)
{
    BSTEventSource_TESLocationClearedEvent_UnregisterSink(QSource_TESLocationClearedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLocationCleared

// @f4 0x1404366b0
namespace ns_TESObjectREFR_Events_SendLocationClearedChange {
void* QSource_TESLocationClearedEvent();
void BSTEventSource_TESLocationClearedEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendLocationClearedChange(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_TESLocationClearedEvent_Notify(QSource_TESLocationClearedEvent(), &pValue);
}
}   // namespace ns_TESObjectREFR_Events_SendLocationClearedChange

// @f4 0x1404366e0
namespace ns_TESObjectREFR_Events_RegisterForLockChanged {
struct Object;
struct Owner;
Owner* QSource_TESLockChangedEvent(Object* object);
void BSTEventSource_TESLockChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLockChanged(Object* object)
{
    BSTEventSource_TESLockChangedEvent_RegisterSink(QSource_TESLockChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLockChanged

// @f4 0x140436710
namespace ns_TESObjectREFR_Events_UnregisterForLockChanged {
struct Object;
struct Owner;
Owner* QSource_TESLockChangedEvent(Object* object);
void BSTEventSource_TESLockChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLockChanged(Object* object)
{
    BSTEventSource_TESLockChangedEvent_UnregisterSink(QSource_TESLockChangedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLockChanged

// @f4 0x140436740
namespace ns_TESObjectREFR_Events_SendLockChanged {
// TESObjectREFR_Events_SendLockChanged: builds an event holding one reference, sends it through the event source,
// then drops the reference it took.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class EventRef : public RefObjectBase, public HandleRefCounted
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(EventRef* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&static_cast<HandleRefCounted*>(a_object)->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    EventRef* object;
};

struct RefEvent
{
    explicit RefEvent(const EventRefPtr& a_ref) throw() : ref(a_ref) {}

    EventRefPtr ref;
};

struct RefEventSource;

RefEventSource* QSource_TESLockChangedEvent() throw();
void BSTEventSource_TESLockChangedEvent_Notify(RefEventSource* a_source, RefEvent* a_event) throw();

void TESObjectREFR_Events_SendLockChanged(const EventRefPtr& a_ref)
{
    RefEvent event(a_ref);
    BSTEventSource_TESLockChangedEvent_Notify(QSource_TESLockChangedEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendLockChanged

// @f4 0x1404367a0
namespace ns_TESObjectREFR_Events_RegisterForLoadGame {
struct Object;
struct Owner;
Owner* QSource_TESLoadGameEvent(Object* object);
void BSTEventSource_TESLoadGameEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLoadGame(Object* object)
{
    BSTEventSource_TESLoadGameEvent_RegisterSink(QSource_TESLoadGameEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLoadGame

// @f4 0x1404367d0
namespace ns_TESObjectREFR_Events_UnregisterForLoadGame {
struct Object;
struct Owner;
Owner* QSource_TESLoadGameEvent(Object* object);
void BSTEventSource_TESLoadGameEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLoadGame(Object* object)
{
    BSTEventSource_TESLoadGameEvent_UnregisterSink(QSource_TESLoadGameEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLoadGame

// @f4 0x140436800
namespace ns_TESObjectREFR_Events_SendLoadGame {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* QSource_TESLoadGameEvent();
void BSTEventSource_TESLoadGameEvent_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendLoadGame()
{
    Scratch scratch;
    BSTEventSource_TESLoadGameEvent_Notify(QSource_TESLoadGameEvent(), &scratch);
}
}   // namespace ns_TESObjectREFR_Events_SendLoadGame

// @f4 0x140436830
namespace ns_TESObjectREFR_Events_RegisterForMagicEffectApply {
struct Object;
struct Owner;
Owner* QSource_TESMagicEffectApplyEvent(Object* object);
void BSTEventSource_TESMagicEffectApplyEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicEffectApply(Object* object)
{
    BSTEventSource_TESMagicEffectApplyEvent_RegisterSink(QSource_TESMagicEffectApplyEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForMagicEffectApply

// @f4 0x140436860
namespace ns_TESObjectREFR_Events_UnregisterForMagicEffectApply {
struct Object;
struct Owner;
Owner* QSource_TESMagicEffectApplyEvent(Object* object);
void BSTEventSource_TESMagicEffectApplyEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicEffectApply(Object* object)
{
    BSTEventSource_TESMagicEffectApplyEvent_UnregisterSink(QSource_TESMagicEffectApplyEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForMagicEffectApply

// @f4 0x140436890
namespace ns_TESObjectREFR_Events_SendMagicEffectApply {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_TESMagicEffectApplyEvent() throw();
void BSTEventSource_TESMagicEffectApplyEvent_Notify(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendMagicEffectApply(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    BSTEventSource_TESMagicEffectApplyEvent_Notify(QSource_TESMagicEffectApplyEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendMagicEffectApply

// @f4 0x140436930
namespace ns_TESObjectREFR_Events_RegisterForMagicWardHit {
struct Object;
struct Owner;
Owner* QSource_TESMagicWardHitEvent(Object* object);
void BSTEventSource_TESMagicWardHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicWardHit(Object* object)
{
    BSTEventSource_TESMagicWardHitEvent_RegisterSink(QSource_TESMagicWardHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForMagicWardHit

// @f4 0x140436960
namespace ns_TESObjectREFR_Events_UnregisterForMagicWardHit {
struct Object;
struct Owner;
Owner* QSource_TESMagicWardHitEvent(Object* object);
void BSTEventSource_TESMagicWardHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicWardHit(Object* object)
{
    BSTEventSource_TESMagicWardHitEvent_UnregisterSink(QSource_TESMagicWardHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForMagicWardHit

// @f4 0x140436990
namespace ns_TESObjectREFR_Events_SendMagicWardHit {
class Counted
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    Counted counted;  // 0x20
};

struct Ref
{
    Target* ptr;
};

struct Request
{
    Target* first;    // 0x00
    Target* second;   // 0x08
    int a;                      // 0x10
    int b;                      // 0x14
};

void* QSource_TESMagicWardHitEvent();
void BSTEventSource_TESMagicWardHitEvent_Notify(void* object, Request* request);

static void Release(Target* object)
{
    if (object)
    {
        Counted* c = &object->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
}

void TESObjectREFR_Events_SendMagicWardHit(Ref* first, Ref* second, int a, int b)
{
    Request request;
    request.first = first->ptr;
    Target* p = first->ptr;
    if (p)
        _InterlockedIncrement(&p->counted.refCount);
    request.first = p;
    request.second = second->ptr;
    Target* q = second->ptr;
    if (q)
        _InterlockedIncrement(&q->counted.refCount);
    request.second = q;
    request.a = a;
    request.b = b;
    BSTEventSource_TESMagicWardHitEvent_Notify(QSource_TESMagicWardHitEvent(), &request);
    Release(request.second);
    Release(request.first);
}
}   // namespace ns_TESObjectREFR_Events_SendMagicWardHit

// @f4 0x140436a40
namespace ns_TESObjectREFR_Events_RegisterForObjectLoaded {
struct Object;
struct Owner;
Owner* QSource_TESObjectLoadedEvent(Object* object);
void BSTEventSource_TESObjectLoadedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForObjectLoaded(Object* object)
{
    BSTEventSource_TESObjectLoadedEvent_RegisterSink(QSource_TESObjectLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForObjectLoaded

// @f4 0x140436a70
namespace ns_TESObjectREFR_Events_UnregisterForObjectLoaded {
struct Object;
struct Owner;
Owner* QSource_TESObjectLoadedEvent(Object* object);
void BSTEventSource_TESObjectLoadedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForObjectLoaded(Object* object)
{
    BSTEventSource_TESObjectLoadedEvent_UnregisterSink(QSource_TESObjectLoadedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForObjectLoaded

// @f4 0x140436aa0
namespace ns_TESObjectREFR_Events_SendObjectLoaded {
struct Key {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* QSource_TESObjectLoadedEvent();
void BSTEventSource_TESObjectLoadedEvent_Notify(void* manager, const Key* key);

void TESObjectREFR_Events_SendObjectLoaded(uint32_t id, bool value)
{
    Key key;
    key.id = id;
    key.value = value;
    BSTEventSource_TESObjectLoadedEvent_Notify(QSource_TESObjectLoadedEvent(), &key);
}
}   // namespace ns_TESObjectREFR_Events_SendObjectLoaded

// @f4 0x140436ad0
namespace ns_TESObjectREFR_Events_RegisterForOpenCloseEvent {
struct Object;
struct Owner;
Owner* QSource_TESOpenCloseEvent(Object* object);
void BSTEventSource_TESOpenCloseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOpenCloseEvent(Object* object)
{
    BSTEventSource_TESOpenCloseEvent_RegisterSink(QSource_TESOpenCloseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOpenCloseEvent

// @f4 0x140436b00
namespace ns_TESObjectREFR_Events_UnregisterForOpenCloseEvent {
struct Object;
struct Owner;
Owner* QSource_TESOpenCloseEvent(Object* object);
void BSTEventSource_TESOpenCloseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(Object* object)
{
    BSTEventSource_TESOpenCloseEvent_UnregisterSink(QSource_TESOpenCloseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOpenCloseEvent

// @f4 0x140436b30
namespace ns_TESObjectREFR_Events_SendOpenCloseEvent {
// Reference-counted interface embedded at +0x20 of a managed object.
// src: modding community
struct RefCounted {
    virtual void unkVirtual();
    virtual void Destroy();
    volatile long refCount;  // +0x08
};

struct ManagedObject {
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted refCounted;  // +0x20
};

struct Handle {
    ManagedObject* first;
    ManagedObject* second;
    bool flag;
};

// Takes the address of the slot: increment the reference count of the object it holds.
static inline void addRef(ManagedObject** pp) {
    ManagedObject* p = *pp;
    if (p)
        _InterlockedIncrement(&p->refCounted.refCount);
    *pp = p;
}

extern "C" {
void* QSource_TESOpenCloseEvent(ManagedObject** a, ManagedObject** b, bool c);
void BSTEventSource_TESOpenCloseEvent_Notify(void* result, Handle* h);
}

void TESObjectREFR_Events_SendOpenCloseEvent(ManagedObject** a, ManagedObject** b, bool c) {
    Handle h;
    h.first = *a;
    addRef(&h.first);
    h.second = *b;
    addRef(&h.second);
    h.flag = c;
    void* result = QSource_TESOpenCloseEvent(a, b, c);
    BSTEventSource_TESOpenCloseEvent_Notify(result, &h);

    if (h.second) {
        RefCounted* rc = &h.second->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
    if (h.first) {
        RefCounted* rc = &h.first->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
}
}   // namespace ns_TESObjectREFR_Events_SendOpenCloseEvent

// @f4 0x140436bd0
namespace ns_TESObjectREFR_Events_RegisterForPackage {
struct Object;
struct Owner;
Owner* QSource_TESPackageEvent(Object* object);
void BSTEventSource_TESPackageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPackage(Object* object)
{
    BSTEventSource_TESPackageEvent_RegisterSink(QSource_TESPackageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForPackage

// @f4 0x140436c00
namespace ns_TESObjectREFR_Events_UnregisterForPackage {
struct Object;
struct Owner;
Owner* QSource_TESPackageEvent(Object* object);
void BSTEventSource_TESPackageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPackage(Object* object)
{
    BSTEventSource_TESPackageEvent_UnregisterSink(QSource_TESPackageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPackage

// @f4 0x140436c30
namespace ns_TESObjectREFR_Events_SendPackage {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_TESPackageEvent(int, Object*, int);
void* BSTEventSource_TESPackageEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendPackage(int apArg1, Object* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = apArg1;
    tmp.mc = apArg3;
    void* result = QSource_TESPackageEvent(apArg1, apArg2, apArg3);
    BSTEventSource_TESPackageEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4* sub = (Object4*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendPackage

// @f4 0x140436ca0
namespace ns_TESObjectREFR_Events_RegisterForPerkEntryRun {
struct Object;
struct Owner;
Owner* QSource_TESPerkEntryRunEvent(Object* object);
void BSTEventSource_TESPerkEntryRunEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPerkEntryRun(Object* object)
{
    BSTEventSource_TESPerkEntryRunEvent_RegisterSink(QSource_TESPerkEntryRunEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForPerkEntryRun

// @f4 0x140436cd0
namespace ns_TESObjectREFR_Events_UnregisterForPerkEntryRun {
struct Object;
struct Owner;
Owner* QSource_TESPerkEntryRunEvent(Object* object);
void BSTEventSource_TESPerkEntryRunEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPerkEntryRun(Object* object)
{
    BSTEventSource_TESPerkEntryRunEvent_UnregisterSink(QSource_TESPerkEntryRunEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPerkEntryRun

// @f4 0x140436d00
namespace ns_TESObjectREFR_Events_SendPerkEntryRun {
struct FirstBase {
    virtual void unk00();
    uint8_t unk08[0x18];
};

struct CountedBase {
    virtual void unk00();
    virtual void release();
    long refCount;

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct CallData {
    RefObject* first;
    RefObject* second;
    uint32_t value;
    uint16_t index;
};

static inline RefObject* retain(RefObject* ptr)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
    return ptr;
}

void* QSource_TESPerkEntryRunEvent(uint32_t value, uint16_t index, RefObject** a, RefObject** b);
void BSTEventSource_TESPerkEntryRunEvent_Notify(void* result, CallData* data);

void TESObjectREFR_Events_SendPerkEntryRun(uint32_t value, uint16_t index, RefObject** a, RefObject** b)
{
    CallData data;
    RefObject* first = *a;
    data.first = first;
    data.first = retain(first);
    RefObject* second = *b;
    data.second = second;
    data.second = retain(second);
    data.value = value;
    data.index = index;

    void* result = QSource_TESPerkEntryRunEvent(value, index, a, b);
    BSTEventSource_TESPerkEntryRunEvent_Notify(result, &data);

    if (data.second)
        data.second->ReleaseReference();
    if (data.first)
        data.first->ReleaseReference();
}
}   // namespace ns_TESObjectREFR_Events_SendPerkEntryRun

// @f4 0x140436db0
namespace ns_TESObjectREFR_Events_RegisterForPickpocketFailed {
struct Object;
struct Owner;
Owner* QSource_TESPickpocketFailedEvent(Object* object);
void BSTEventSource_TESPickpocketFailedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickpocketFailed(Object* object)
{
    BSTEventSource_TESPickpocketFailedEvent_RegisterSink(QSource_TESPickpocketFailedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForPickpocketFailed

// @f4 0x140436de0
namespace ns_TESObjectREFR_Events_UnregisterForPickpocketFailed {
struct Object;
struct Owner;
Owner* QSource_TESPickpocketFailedEvent(Object* object);
void BSTEventSource_TESPickpocketFailedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickpocketFailed(Object* object)
{
    BSTEventSource_TESPickpocketFailedEvent_UnregisterSink(QSource_TESPickpocketFailedEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPickpocketFailed

// @f4 0x140436e70
namespace ns_TESObjectREFR_Events_RegisterForQuestInit {
struct Object;
struct Owner;
Owner* QSource_TESQuestInitEvent(Object* object);
void BSTEventSource_TESQuestInitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestInit(Object* object)
{
    BSTEventSource_TESQuestInitEvent_RegisterSink(QSource_TESQuestInitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestInit

// @f4 0x140436ea0
namespace ns_TESObjectREFR_Events_UnregisterForQuestInit {
struct Object;
struct Owner;
Owner* QSource_TESQuestInitEvent(Object* object);
void BSTEventSource_TESQuestInitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestInit(Object* object)
{
    BSTEventSource_TESQuestInitEvent_UnregisterSink(QSource_TESQuestInitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForQuestInit

// @f4 0x140436ed0
namespace ns_TESObjectREFR_Events_SendQuestInit {
void* QSource_TESQuestInitEvent();
void BSTEventSource_TESQuestInitEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendQuestInit(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESQuestInitEvent_Notify(QSource_TESQuestInitEvent(), &iValue);
}
}   // namespace ns_TESObjectREFR_Events_SendQuestInit

// @f4 0x140436f00
namespace ns_TESObjectREFR_Events_RegisterForQuestStage {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageEvent(Object* object);
void BSTEventSource_TESQuestStageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStage(Object* object)
{
    BSTEventSource_TESQuestStageEvent_RegisterSink(QSource_TESQuestStageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStage

// @f4 0x140436f30
namespace ns_TESObjectREFR_Events_UnregisterForQuestStage {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageEvent(Object* object);
void BSTEventSource_TESQuestStageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStage(Object* object)
{
    BSTEventSource_TESQuestStageEvent_UnregisterSink(QSource_TESQuestStageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForQuestStage

// @f4 0x140436f60
namespace ns_TESObjectREFR_Events_SendQuestStage {
uint64_t QSource_TESQuestStageEvent();
uint64_t BSTEventSource_TESQuestStageEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendQuestStage(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint16_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    localState1.value2 = static_cast<uint32_t>(arg1);
    localState1.value3 = static_cast<uint16_t>(arg2);
    localState1.value4 = static_cast<uint8_t>(arg3);
    const uint64_t callResult351 = QSource_TESQuestStageEvent();
    const uint64_t callResult481 = BSTEventSource_TESQuestStageEvent_Notify(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value1;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStage

// @f4 0x140436fc0
namespace ns_TESObjectREFR_Events_RegisterForQuestStageItemDone {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageItemDoneEvent(Object* object);
void BSTEventSource_TESQuestStageItemDoneEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStageItemDone(Object* object)
{
    BSTEventSource_TESQuestStageItemDoneEvent_RegisterSink(QSource_TESQuestStageItemDoneEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStageItemDone

// @f4 0x140436ff0
namespace ns_TESObjectREFR_Events_UnregisterForQuestStageItemDone {
struct Object;
struct Owner;
Owner* QSource_TESQuestStageItemDoneEvent(Object* object);
void BSTEventSource_TESQuestStageItemDoneEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStageItemDone(Object* object)
{
    BSTEventSource_TESQuestStageItemDoneEvent_UnregisterSink(QSource_TESQuestStageItemDoneEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForQuestStageItemDone

// @f4 0x140437020
namespace ns_TESObjectREFR_Events_SendQuestStageItemDone {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned short u4;
	unsigned char u6;
	char pad07[0x1];
};

unsigned __int64 QSource_TESQuestStageItemDoneEvent();
void BSTEventSource_TESQuestStageItemDoneEvent_Notify(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStageItemDone(unsigned int auiArg0, unsigned short auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned short)auiArg1;
	kLocal20.u6 = (unsigned char)auiArg2;
	unsigned __int64 r0 = QSource_TESQuestStageItemDoneEvent();
	BSTEventSource_TESQuestStageItemDoneEvent_Notify(r0, &kLocal20);
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStageItemDone

// @f4 0x140437050
namespace ns_TESObjectREFR_Events_RegisterForQuestStartStop {
struct Object;
struct Owner;
Owner* QSource_TESQuestStartStopEvent(Object* object);
void BSTEventSource_TESQuestStartStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStartStop(Object* object)
{
    BSTEventSource_TESQuestStartStopEvent_RegisterSink(QSource_TESQuestStartStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForQuestStartStop

// @f4 0x140437080
namespace ns_TESObjectREFR_Events_UnregisterForQuestStartStop {
struct Object;
struct Owner;
Owner* QSource_TESQuestStartStopEvent(Object* object);
void BSTEventSource_TESQuestStartStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStartStop(Object* object)
{
    BSTEventSource_TESQuestStartStopEvent_UnregisterSink(QSource_TESQuestStartStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForQuestStartStop

// @f4 0x1404370b0
namespace ns_TESObjectREFR_Events_SendQuestStartStop {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	char pad06[0x2];
};

unsigned __int64 QSource_TESQuestStartStopEvent();
void BSTEventSource_TESQuestStartStopEvent_Notify(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStartStop(unsigned int auiArg0, unsigned char auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned char)auiArg1;
	kLocal20.u5 = (unsigned char)auiArg2;
	unsigned __int64 r0 = QSource_TESQuestStartStopEvent();
	BSTEventSource_TESQuestStartStopEvent_Notify(r0, &kLocal20);
}
}   // namespace ns_TESObjectREFR_Events_SendQuestStartStop

// @f4 0x1404370e0
namespace ns_TESObjectREFR_Events_RegisterForReset {
struct Object;
struct Owner;
Owner* QSource_TESResetEvent(Object* object);
void BSTEventSource_TESResetEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForReset(Object* object)
{
    BSTEventSource_TESResetEvent_RegisterSink(QSource_TESResetEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForReset

// @f4 0x140437110
namespace ns_TESObjectREFR_Events_UnregisterForReset {
struct Object;
struct Owner;
Owner* QSource_TESResetEvent(Object* object);
void BSTEventSource_TESResetEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForReset(Object* object)
{
    BSTEventSource_TESResetEvent_UnregisterSink(QSource_TESResetEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForReset

// @f4 0x1404371a0
namespace ns_TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent {
struct Object;
struct Owner;
Owner* QSource_TESResolveNPCTemplatesEvent(Object* object);
void BSTEventSource_TESResolveNPCTemplatesEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(Object* object)
{
    BSTEventSource_TESResolveNPCTemplatesEvent_RegisterSink(QSource_TESResolveNPCTemplatesEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent

// @f4 0x1404371d0
namespace ns_TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent {
struct Object;
struct Owner;
Owner* QSource_TESResolveNPCTemplatesEvent(Object* object);
void BSTEventSource_TESResolveNPCTemplatesEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(Object* object)
{
    BSTEventSource_TESResolveNPCTemplatesEvent_UnregisterSink(QSource_TESResolveNPCTemplatesEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent

// @f4 0x140437200
namespace ns_TESObjectREFR_Events_SendResolveNPCTemplatesEvent {
void* QSource_TESResolveNPCTemplatesEvent();
void BSTEventSource_TESResolveNPCTemplatesEvent_Notify(void* apThis, int* apValue);

void TESObjectREFR_Events_SendResolveNPCTemplatesEvent(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_TESResolveNPCTemplatesEvent_Notify(QSource_TESResolveNPCTemplatesEvent(), &iValue);
}
}   // namespace ns_TESObjectREFR_Events_SendResolveNPCTemplatesEvent

// @f4 0x140437230
namespace ns_TESObjectREFR_Events_RegisterForScene {
struct Object;
struct Owner;
Owner* QSource_TESSceneEvent(Object* object);
void BSTEventSource_TESSceneEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScene(Object* object)
{
    BSTEventSource_TESSceneEvent_RegisterSink(QSource_TESSceneEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForScene

// @f4 0x140437260
namespace ns_TESObjectREFR_Events_UnregisterForScene {
struct Object;
struct Owner;
Owner* QSource_TESSceneEvent(Object* object);
void BSTEventSource_TESSceneEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScene(Object* object)
{
    BSTEventSource_TESSceneEvent_UnregisterSink(QSource_TESSceneEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForScene

// @f4 0x140437290
namespace ns_TESObjectREFR_Events_SendScene {
uint64_t QSource_TESSceneEvent();
uint64_t BSTEventSource_TESSceneEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendScene(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint16_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value3 = static_cast<uint16_t>(arg3);
    localState1.value4 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    const uint64_t callResult351 = QSource_TESSceneEvent();
    const uint64_t callResult481 = BSTEventSource_TESSceneEvent_Notify(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value4;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendScene

// @f4 0x1404372f0
namespace ns_TESObjectREFR_Events_RegisterForSceneAction {
struct Object;
struct Owner;
Owner* QSource_TESSceneActionEvent(Object* object);
void BSTEventSource_TESSceneActionEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSceneAction(Object* object)
{
    BSTEventSource_TESSceneActionEvent_RegisterSink(QSource_TESSceneActionEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSceneAction

// @f4 0x140437320
namespace ns_TESObjectREFR_Events_UnregisterForSceneAction {
struct Object;
struct Owner;
Owner* QSource_TESSceneActionEvent(Object* object);
void BSTEventSource_TESSceneActionEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSceneAction(Object* object)
{
    BSTEventSource_TESSceneActionEvent_UnregisterSink(QSource_TESSceneActionEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSceneAction

// @f4 0x140437350
namespace ns_TESObjectREFR_Events_SendSceneAction {
uint64_t QSource_TESSceneActionEvent(uint64_t);
uint64_t BSTEventSource_TESSceneActionEvent_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_60 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendSceneAction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
        uint16_t value5;
        uint64_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value5 = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    localState1.value3 = static_cast<uint32_t>(arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg6);
    localState1.value4 = static_cast<uint32_t>(arg4);
    localState1.value6 = value321;
    if (!(value321 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
    }
    const uint64_t callResult541 = QSource_TESSceneActionEvent(value321);
    const uint64_t callResult671 = BSTEventSource_TESSceneActionEvent_Notify(callResult541, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value721 = localState1.value6;
    if (value721 == 0) {
        return callResult671;
    } else {
        const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value721)->value));
        if (atomicValue821 != 0) {
            return callResult671;
        } else {
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value721);
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface_60*>(value721)->Invoke(1);
            return callResult961;
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSceneAction

// @f4 0x1404373c0
namespace ns_TESObjectREFR_Events_RegisterForScenePhase {
struct Object;
struct Owner;
Owner* QSource_TESScenePhaseEvent(Object* object);
void BSTEventSource_TESScenePhaseEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScenePhase(Object* object)
{
    BSTEventSource_TESScenePhaseEvent_RegisterSink(QSource_TESScenePhaseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForScenePhase

// @f4 0x1404373f0
namespace ns_TESObjectREFR_Events_UnregisterForScenePhase {
struct Object;
struct Owner;
Owner* QSource_TESScenePhaseEvent(Object* object);
void BSTEventSource_TESScenePhaseEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScenePhase(Object* object)
{
    BSTEventSource_TESScenePhaseEvent_UnregisterSink(QSource_TESScenePhaseEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForScenePhase

// @f4 0x140437420
namespace ns_TESObjectREFR_Events_SendScenePhase {
// src: modding community (NiRefObject: reference count at 0x08)
struct LocalNiRefObject
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct LocalNiPointer
{
    LocalNiPointer(const LocalNiPointer& other) : object(other.object)
    {
        if (object)
        {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~LocalNiPointer()
    {
        LocalNiRefObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    LocalNiRefObject* object;
};

// The event sent to the handlers.
struct Event
{
    Event(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const LocalNiPointer& e) : a(a), b(b), c(c), d(d), e(e) {}

    uint32_t            a; // 0x00
    uint32_t            b; // 0x04
    uint32_t            c; // 0x08
    uint16_t            d; // 0x0C
    LocalNiPointer e; // 0x10
};

struct Dispatcher
{
    void BSTEventSource_TESScenePhaseEvent_Notify(const Event* event) throw(); // sends the event
};

Dispatcher* QSource_TESScenePhaseEvent() throw(); // the dispatcher

// Sends the event built from the arguments.
void TESObjectREFR_Events_SendScenePhase(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const LocalNiPointer& e)
{
    Event event(a, b, c, d, e);
    QSource_TESScenePhaseEvent()->BSTEventSource_TESScenePhaseEvent_Notify(&event);
}
}   // namespace ns_TESObjectREFR_Events_SendScenePhase

// @f4 0x140437490
namespace ns_TESObjectREFR_Events_RegisterForSellEvent {
struct Object;
struct Owner;
Owner* QSource_TESSellEvent(Object* object);
void BSTEventSource_TESSellEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSellEvent(Object* object)
{
    BSTEventSource_TESSellEvent_RegisterSink(QSource_TESSellEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSellEvent

// @f4 0x1404374c0
namespace ns_TESObjectREFR_Events_UnregisterForSellEvent {
struct Object;
struct Owner;
Owner* QSource_TESSellEvent(Object* object);
void BSTEventSource_TESSellEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSellEvent(Object* object)
{
    BSTEventSource_TESSellEvent_UnregisterSink(QSource_TESSellEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSellEvent

// @f4 0x1404374f0
namespace ns_TESObjectREFR_Events_SendSellEvent {
extern "C" void* QSource_TESSellEvent();
extern "C" void BSTEventSource_TESSellEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct DecRef {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
    uint16_t unk0c;
};

extern "C" void TESObjectREFR_Events_SendSellEvent(Cls* self, uint32_t a2, uint16_t a3)
{
    void* rax = self->unk00;
    Arg arg;
    arg.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = a2;
    arg.unk0c = a3;
    void* r = QSource_TESSellEvent();
    BSTEventSource_TESSellEvent_Notify(r, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        DecRef* rc = reinterpret_cast<DecRef*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSellEvent

// @f4 0x140437560
namespace ns_TESObjectREFR_Events_RegisterForSleepStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStartEvent(Object* object);
void BSTEventSource_TESSleepStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStartEvent(Object* object)
{
    BSTEventSource_TESSleepStartEvent_RegisterSink(QSource_TESSleepStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSleepStartEvent

// @f4 0x140437590
namespace ns_TESObjectREFR_Events_UnregisterForSleepStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStartEvent(Object* object);
void BSTEventSource_TESSleepStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStartEvent(Object* object)
{
    BSTEventSource_TESSleepStartEvent_UnregisterSink(QSource_TESSleepStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSleepStartEvent

// @f4 0x1404375c0
namespace ns_TESObjectREFR_Events_SendSleepStartEvent {
struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESSleepStartEvent {
    TESSleepStartEvent(float start, float end, NiPointer<TESObjectREFR> bed) throw()
        : fStartTime(start), fDesiredEndTime(end), spBed(bed) {}
    float fStartTime;
    float fDesiredEndTime;
    NiPointer<TESObjectREFR> spBed;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESSleepStartEvent>* QSource_TESSleepStartEvent() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404375c0
void SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed);
}

void TESObjectREFR_Events::SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed)
{
    TESSleepStartEvent evn(afStartTime, afDesiredEndTime, aBed);
    QSource_TESSleepStartEvent()->Notify(evn);
}
}   // namespace ns_TESObjectREFR_Events_SendSleepStartEvent

// @f4 0x140437660
namespace ns_TESObjectREFR_Events_RegisterForSleepStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStopEvent(Object* object);
void BSTEventSource_TESSleepStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStopEvent(Object* object)
{
    BSTEventSource_TESSleepStopEvent_RegisterSink(QSource_TESSleepStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSleepStopEvent

// @f4 0x140437690
namespace ns_TESObjectREFR_Events_UnregisterForSleepStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESSleepStopEvent(Object* object);
void BSTEventSource_TESSleepStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStopEvent(Object* object)
{
    BSTEventSource_TESSleepStopEvent_UnregisterSink(QSource_TESSleepStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSleepStopEvent

// @f4 0x1404376c0
namespace ns_TESObjectREFR_Events_SendSleepStopEvent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8(Object*);
    int m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
};

struct StackObj20
{
    unsigned char m0;
    uint8_t pad1[0x7];
    Object4* m8;
};


void* QSource_TESSleepStopEvent();
void* BSTEventSource_TESSleepStopEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendSleepStopEvent(unsigned char apArg1, Object* apArg2)
{
    StackObj20 tmp;
    Object2* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = (Object2*)value;
    }
    tmp.m0 = apArg1;
    tmp.m8 = (Object4*)value2;
    if (value2 != 0)
    {
        _InterlockedIncrement((long*)&value2->m28);
    }
    tmp.m8 = (Object4*)value2;
    if (value2 != 0)
    {
        Object3* sub = (Object3*)&value2->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->unk8(apArg2);
        }
    }
    void* result3 = QSource_TESSleepStopEvent();
    BSTEventSource_TESSleepStopEvent_Notify(result3, &tmp);
    int value11 = -1;
    if (tmp.m8 != 0)
    {
        Object5* sub2 = (Object5*)&tmp.m8->m20;
        value11 = _InterlockedExchangeAdd((long*)&sub2->m8, value11) - 1;
        if ((value11 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSleepStopEvent

// @f4 0x140437750
namespace ns_TESObjectREFR_Events_RegisterForSpellCast {
struct Object;
struct Owner;
Owner* QSource_TESSpellCastEvent(Object* object);
void BSTEventSource_TESSpellCastEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSpellCast(Object* object)
{
    BSTEventSource_TESSpellCastEvent_RegisterSink(QSource_TESSpellCastEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSpellCast

// @f4 0x140437780
namespace ns_TESObjectREFR_Events_UnregisterForSpellCast {
struct Object;
struct Owner;
Owner* QSource_TESSpellCastEvent(Object* object);
void BSTEventSource_TESSpellCastEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSpellCast(Object* object)
{
    BSTEventSource_TESSpellCastEvent_UnregisterSink(QSource_TESSpellCastEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSpellCast

// @f4 0x1404377b0
namespace ns_TESObjectREFR_Events_SendSpellCast {
extern "C" void* QSource_TESSpellCastEvent();
extern "C" void BSTEventSource_TESSpellCastEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCountedInc {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendSpellCast(Cls* self, uint32_t value)
{
    Arg arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc* rc0 = reinterpret_cast<RefCountedInc*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = QSource_TESSpellCastEvent();
    BSTEventSource_TESSpellCastEvent_Notify(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec* rc = reinterpret_cast<RefCountedDec*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendSpellCast

// @f4 0x140437810
namespace ns_TESObjectREFR_Events_RegisterForTopicInfo {
struct Object;
struct Owner;
Owner* QSource_TESTopicInfoEvent(Object* object);
void BSTEventSource_TESTopicInfoEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTopicInfo(Object* object)
{
    BSTEventSource_TESTopicInfoEvent_RegisterSink(QSource_TESTopicInfoEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTopicInfo

// @f4 0x140437840
namespace ns_TESObjectREFR_Events_UnregisterForTopicInfo {
struct Object;
struct Owner;
Owner* QSource_TESTopicInfoEvent(Object* object);
void BSTEventSource_TESTopicInfoEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTopicInfo(Object* object)
{
    BSTEventSource_TESTopicInfoEvent_UnregisterSink(QSource_TESTopicInfoEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTopicInfo

// @f4 0x140437870
namespace ns_TESObjectREFR_Events_SendTopicInfo {
// A reference header reached through a sub-object at +0x20 of the owning
// object; the count is eight bytes in and slot 1 of its vtable destroys it.
struct AssetRef
{
    virtual void Slot0();
    virtual void Release();          // slot 1
    volatile long m_iCount;          // +0x08
};

struct Asset
{
    uint8_t m_auGap00[0x20];
    AssetRef m_ref;                  // +0x20
};

struct Reference
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_lRefCount;       // +0x08
};

// The payload handed to the task dispatcher.
struct TaskParams
{
    Asset*     m_pAsset;             // +0x00
    Reference* m_pRef;               // +0x08
    int32_t    m_iFirst;             // +0x10
    int32_t    m_iSecond;            // +0x14
    uint16_t   m_usThird;            // +0x18
};

extern "C" void* QSource_TESTopicInfoEvent();
extern "C" void BSTEventSource_TESTopicInfoEvent_Notify(void* pTable, TaskParams* pParams);

// src: reasoned name — builds the task payload from the caller's arguments and
// hands it to the task table.
void TESObjectREFR_Events_SendTopicInfo(int32_t iFirst, Asset** ppAsset, int32_t iSecond, uint16_t usThird,
                   Reference** ppRef)
{
    TaskParams params;

    Asset* pAsset = *ppAsset;
    params.m_pAsset = pAsset;
    if (pAsset)
        _InterlockedIncrement(&pAsset->m_ref.m_iCount);
    params.m_pAsset = pAsset;

    params.m_pRef = *ppRef;
    if (params.m_pRef)
        _InterlockedIncrement(&params.m_pRef->m_lRefCount);

    params.m_iFirst = iFirst;
    params.m_iSecond = iSecond;
    params.m_usThird = usThird;

    BSTEventSource_TESTopicInfoEvent_Notify(QSource_TESTopicInfoEvent(), &params);

    if (params.m_pRef)
    {
        Reference* pRef = params.m_pRef;
        if (_InterlockedDecrement(&pRef->m_lRefCount) == 0)
            pRef->DeleteThis(1);
    }

    if (params.m_pAsset)
    {
        AssetRef* pRef = &params.m_pAsset->m_ref;
        if ((_InterlockedDecrement(&pRef->m_iCount) & 0x3ff) == 0)
            pRef->Release();
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTopicInfo

// @f4 0x140437910
namespace ns_TESObjectREFR_Events_RegisterForTrackedStatsEvent {
struct Object;
struct Owner;
Owner* QSource_TESTrackedStatsEvent(Object* object);
void BSTEventSource_TESTrackedStatsEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrackedStatsEvent(Object* object)
{
    BSTEventSource_TESTrackedStatsEvent_RegisterSink(QSource_TESTrackedStatsEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTrackedStatsEvent

// @f4 0x140437940
namespace ns_TESObjectREFR_Events_UnregisterForTrackedStatsEvent {
struct Object;
struct Owner;
Owner* QSource_TESTrackedStatsEvent(Object* object);
void BSTEventSource_TESTrackedStatsEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrackedStatsEvent(Object* object)
{
    BSTEventSource_TESTrackedStatsEvent_UnregisterSink(QSource_TESTrackedStatsEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTrackedStatsEvent

// @f4 0x140437970
namespace ns_TESObjectREFR_Events_SendTrackedStatsEvent {
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void* QSource_TESTrackedStatsEvent();
extern "C" void BSTEventSource_TESTrackedStatsEvent_Notify(void* self, void* item);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void TESObjectREFR_Events_SendTrackedStatsEvent(void* src, uint32_t value)
{
    uint8_t local[0x10];
    BSFixedString_ctor_2(local, src);
    *reinterpret_cast<uint32_t*>(local + 8) = value;
    void* obj = QSource_TESTrackedStatsEvent();
    BSTEventSource_TESTrackedStatsEvent_Notify(obj, local);
    BSFixedString_dtor(local);
}
}   // namespace ns_TESObjectREFR_Events_SendTrackedStatsEvent

// @f4 0x1404379c0
namespace ns_TESObjectREFR_Events_RegisterForTranslationEvent {
struct Object;
struct Owner;
Owner* QSource_TESObjectREFRTranslationEvent(Object* object);
void BSTEventSource_TESObjectREFRTranslationEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTranslationEvent(Object* object)
{
    BSTEventSource_TESObjectREFRTranslationEvent_RegisterSink(QSource_TESObjectREFRTranslationEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTranslationEvent

// @f4 0x1404379f0
namespace ns_TESObjectREFR_Events_UnregisterForTranslationEvent {
struct Object;
struct Owner;
Owner* QSource_TESObjectREFRTranslationEvent(Object* object);
void BSTEventSource_TESObjectREFRTranslationEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTranslationEvent(Object* object)
{
    BSTEventSource_TESObjectREFRTranslationEvent_UnregisterSink(QSource_TESObjectREFRTranslationEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTranslationEvent

// @f4 0x140437a20
namespace ns_TESObjectREFR_Events_SendTranslationEvent {
extern "C" void* QSource_TESObjectREFRTranslationEvent();
extern "C" void BSTEventSource_TESObjectREFRTranslationEvent_Notify(void* self, void* arg);

struct Cls {
    void* unk00;
};

struct RefCountedInc {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendTranslationEvent(Cls* self, uint32_t value)
{
    Arg arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc* rc0 = reinterpret_cast<RefCountedInc*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = QSource_TESObjectREFRTranslationEvent();
    BSTEventSource_TESObjectREFRTranslationEvent_Notify(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec* rc = reinterpret_cast<RefCountedDec*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendTranslationEvent

// @f4 0x140437a80
namespace ns_TESObjectREFR_Events_RegisterForTrapHit {
struct Object;
struct Owner;
Owner* QSource_TESTrapHitEvent(Object* object);
void BSTEventSource_TESTrapHitEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrapHit(Object* object)
{
    BSTEventSource_TESTrapHitEvent_RegisterSink(QSource_TESTrapHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTrapHit

// @f4 0x140437ab0
namespace ns_TESObjectREFR_Events_UnregisterForTrapHit {
struct Object;
struct Owner;
Owner* QSource_TESTrapHitEvent(Object* object);
void BSTEventSource_TESTrapHitEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrapHit(Object* object)
{
    BSTEventSource_TESTrapHitEvent_UnregisterSink(QSource_TESTrapHitEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTrapHit

// @f4 0x140437ae0
namespace ns_TESObjectREFR_Events_SendTrapHit {
// TESObjectREFR_Events_SendTrapHit: builds an event from the two references, the two positions and the extra
// values, sends it through the event source, then drops the references it took.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class EventRef : public RefObjectBase, public HandleRefCounted
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(EventRef* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&static_cast<HandleRefCounted*>(a_object)->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    EventRef* object;
};

struct EventPosition
{
    EventPosition(const EventPosition& a_rhs) throw() : value(a_rhs.value) {}

    __m128 value;
};

struct RefPairEvent
{
    RefPairEvent(const EventRefPtr& a_first, const EventRefPtr& a_second, unsigned int a_type,
                 const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                 bool a_flag, unsigned int a_value2) throw() :
        first(a_first),
        second(a_second),
        type(a_type),
        from(a_from),
        to(a_to),
        value1(a_value1),
        value2(a_value2),
        flag(a_flag)
    {
    }

    EventRefPtr first;
    EventRefPtr second;
    unsigned int type;
    EventPosition from;
    EventPosition to;
    unsigned int value1;
    unsigned int value2;
    bool flag;
};

struct RefPairEventSource;

RefPairEventSource* QSource_TESTrapHitEvent() throw();
void BSTEventSource_TESTrapHitEvent_Notify(RefPairEventSource* a_source, RefPairEvent* a_event) throw();

void TESObjectREFR_Events_SendTrapHit(unsigned int a_type, const EventRefPtr& a_first, const EventRefPtr& a_second,
                   const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                   bool a_flag, unsigned int a_value2)
{
    RefPairEvent event(a_first, a_second, a_type, a_from, a_to, a_value1, a_flag, a_value2);
    BSTEventSource_TESTrapHitEvent_Notify(QSource_TESTrapHitEvent(), &event);
}
}   // namespace ns_TESObjectREFR_Events_SendTrapHit

// @f4 0x140437bc0
namespace ns_TESObjectREFR_Events_RegisterForTrigger {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEvent(Object* object);
void BSTEventSource_TESTriggerEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrigger(Object* object)
{
    BSTEventSource_TESTriggerEvent_RegisterSink(QSource_TESTriggerEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTrigger

// @f4 0x140437bf0
namespace ns_TESObjectREFR_Events_UnregisterForTrigger {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEvent(Object* object);
void BSTEventSource_TESTriggerEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrigger(Object* object)
{
    BSTEventSource_TESTriggerEvent_UnregisterSink(QSource_TESTriggerEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTrigger

// @f4 0x140437c20
namespace ns_TESObjectREFR_Events_SendTrigger {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESTriggerEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTrigger(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESTriggerEvent_Notify(QSource_TESTriggerEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTrigger

// @f4 0x140437cc0
namespace ns_TESObjectREFR_Events_RegisterForTriggerEnter {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEnterEvent(Object* object);
void BSTEventSource_TESTriggerEnterEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerEnter(Object* object)
{
    BSTEventSource_TESTriggerEnterEvent_RegisterSink(QSource_TESTriggerEnterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTriggerEnter

// @f4 0x140437cf0
namespace ns_TESObjectREFR_Events_UnregisterForTriggerEnter {
struct Object;
struct Owner;
Owner* QSource_TESTriggerEnterEvent(Object* object);
void BSTEventSource_TESTriggerEnterEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerEnter(Object* object)
{
    BSTEventSource_TESTriggerEnterEvent_UnregisterSink(QSource_TESTriggerEnterEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTriggerEnter

// @f4 0x140437d20
namespace ns_TESObjectREFR_Events_SendTriggerEnter {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESTriggerEnterEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerEnterEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerEnter(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESTriggerEnterEvent_Notify(QSource_TESTriggerEnterEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTriggerEnter

// @f4 0x140437dc0
namespace ns_TESObjectREFR_Events_RegisterForTriggerLeave {
struct Object;
struct Owner;
Owner* QSource_TESTriggerLeaveEvent(Object* object);
void BSTEventSource_TESTriggerLeaveEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerLeave(Object* object)
{
    BSTEventSource_TESTriggerLeaveEvent_RegisterSink(QSource_TESTriggerLeaveEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForTriggerLeave

// @f4 0x140437df0
namespace ns_TESObjectREFR_Events_UnregisterForTriggerLeave {
struct Object;
struct Owner;
Owner* QSource_TESTriggerLeaveEvent(Object* object);
void BSTEventSource_TESTriggerLeaveEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerLeave(Object* object)
{
    BSTEventSource_TESTriggerLeaveEvent_UnregisterSink(QSource_TESTriggerLeaveEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForTriggerLeave

// @f4 0x140437e20
namespace ns_TESObjectREFR_Events_SendTriggerLeave {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_TESTriggerLeaveEvent(SmartPointer& a, SmartPointer& b);
void BSTEventSource_TESTriggerLeaveEvent_Notify(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerLeave(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_TESTriggerLeaveEvent_Notify(QSource_TESTriggerLeaveEvent(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace ns_TESObjectREFR_Events_SendTriggerLeave

// @f4 0x140437ec0
namespace ns_TESObjectREFR_Events_RegisterForUniqueIDChange {
struct Object;
struct Owner;
Owner* QSource_TESUniqueIDChangeEvent(Object* object);
void BSTEventSource_TESUniqueIDChangeEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForUniqueIDChange(Object* object)
{
    BSTEventSource_TESUniqueIDChangeEvent_RegisterSink(QSource_TESUniqueIDChangeEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForUniqueIDChange

// @f4 0x140437ef0
namespace ns_TESObjectREFR_Events_UnregisterForUniqueIDChange {
struct Object;
struct Owner;
Owner* QSource_TESUniqueIDChangeEvent(Object* object);
void BSTEventSource_TESUniqueIDChangeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForUniqueIDChange(Object* object)
{
    BSTEventSource_TESUniqueIDChangeEvent_UnregisterSink(QSource_TESUniqueIDChangeEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForUniqueIDChange

// @f4 0x140437f20
namespace ns_TESObjectREFR_Events_SendUniqueIDChange {
extern "C" void* QSource_TESUniqueIDChangeEvent();
extern "C" void BSTEventSource_TESUniqueIDChangeEvent_Notify(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendUniqueIDChange(uint16_t a, uint32_t b, uint16_t c, uint32_t d, uint32_t e)
{
    struct Params {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint16_t unk0c;
        uint16_t unk0e;
    };
    Params params;
    params.unk00 = b;
    params.unk04 = d;
    params.unk0c = a;
    params.unk0e = c;
    params.unk08 = e;
    void* obj = QSource_TESUniqueIDChangeEvent();
    BSTEventSource_TESUniqueIDChangeEvent_Notify(obj, &params);
}
}   // namespace ns_TESObjectREFR_Events_SendUniqueIDChange

// @f4 0x140437f60
namespace ns_TESObjectREFR_Events_RegisterForWaitStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStartEvent(Object* object);
void BSTEventSource_TESWaitStartEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStartEvent(Object* object)
{
    BSTEventSource_TESWaitStartEvent_RegisterSink(QSource_TESWaitStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForWaitStartEvent

// @f4 0x140437f90
namespace ns_TESObjectREFR_Events_UnregisterForWaitStartEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStartEvent(Object* object);
void BSTEventSource_TESWaitStartEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStartEvent(Object* object)
{
    BSTEventSource_TESWaitStartEvent_UnregisterSink(QSource_TESWaitStartEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWaitStartEvent

// @f4 0x140437fc0
namespace ns_TESObjectREFR_Events_SendWaitStartEvent {
struct Pair {
  float first;
  float second;
};

void *QSource_TESWaitStartEvent();
void BSTEventSource_TESWaitStartEvent_Notify(void *object, const Pair *pair);

void TESObjectREFR_Events_SendWaitStartEvent(float first, float second) {
  Pair pair = {first, second};
  void *result = QSource_TESWaitStartEvent();
  BSTEventSource_TESWaitStartEvent_Notify(result, &pair);
}
}   // namespace ns_TESObjectREFR_Events_SendWaitStartEvent

// @f4 0x140437ff0
namespace ns_TESObjectREFR_Events_RegisterForWaitStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStopEvent(Object* object);
void BSTEventSource_TESWaitStopEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStopEvent(Object* object)
{
    BSTEventSource_TESWaitStopEvent_RegisterSink(QSource_TESWaitStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForWaitStopEvent

// @f4 0x140438020
namespace ns_TESObjectREFR_Events_UnregisterForWaitStopEvent {
struct Object;
struct Owner;
Owner* QSource_TESWaitStopEvent(Object* object);
void BSTEventSource_TESWaitStopEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStopEvent(Object* object)
{
    BSTEventSource_TESWaitStopEvent_UnregisterSink(QSource_TESWaitStopEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForWaitStopEvent

// @f4 0x140438050
namespace ns_TESObjectREFR_Events_SendWaitStopEvent {
uint64_t QSource_TESWaitStopEvent();
uint64_t BSTEventSource_TESWaitStopEvent_Notify(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendWaitStopEvent(uint64_t arg1)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(arg1);
    const uint64_t callResult1 = QSource_TESWaitStopEvent();
    const uint64_t callResult2 = BSTEventSource_TESWaitStopEvent_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_TESObjectREFR_Events_SendWaitStopEvent

// @f4 0x140438080
namespace ns_TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESSwitchRaceCompleteEvent(Object* object);
void BSTEventSource_TESSwitchRaceCompleteEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(Object* object)
{
    BSTEventSource_TESSwitchRaceCompleteEvent_RegisterSink(QSource_TESSwitchRaceCompleteEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent

// @f4 0x1404380b0
namespace ns_TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent {
struct Object;
struct Owner;
Owner* QSource_TESSwitchRaceCompleteEvent(Object* object);
void BSTEventSource_TESSwitchRaceCompleteEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(Object* object)
{
    BSTEventSource_TESSwitchRaceCompleteEvent_UnregisterSink(QSource_TESSwitchRaceCompleteEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent

// @f4 0x140438140
namespace ns_TESObjectREFR_Events_RegisterForConsciousnessEvent {
struct Object;
struct Owner;
Owner* QSource_TESConsciousnessEvent(Object* object);
void BSTEventSource_TESConsciousnessEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForConsciousnessEvent(Object* object)
{
    BSTEventSource_TESConsciousnessEvent_RegisterSink(QSource_TESConsciousnessEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForConsciousnessEvent

// @f4 0x140438170
namespace ns_TESObjectREFR_Events_UnregisterForConsciousnessEvent {
struct Object;
struct Owner;
Owner* QSource_TESConsciousnessEvent(Object* object);
void BSTEventSource_TESConsciousnessEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForConsciousnessEvent(Object* object)
{
    BSTEventSource_TESConsciousnessEvent_UnregisterSink(QSource_TESConsciousnessEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForConsciousnessEvent

// @f4 0x1404381a0
namespace ns_TESObjectREFR_Events_SendConsciousnessEvent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20
{
    Object3* m0; // +0x0
    unsigned char m8; // +0x8
};


void* QSource_TESConsciousnessEvent(unsigned char, Object*);
void* BSTEventSource_TESConsciousnessEvent_Notify(void*, void*);

void TESObjectREFR_Events_SendConsciousnessEvent(unsigned char apArg1, Object* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = (Object3*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m28);
    }
    tmp.m0 = (Object3*)value2;
    tmp.m8 = apArg1;
    void* result = QSource_TESConsciousnessEvent(apArg1, apArg2);
    BSTEventSource_TESConsciousnessEvent_Notify(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4* sub = (Object4*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    if (apArg2->m0 != 0)
    {
        Object5* sub2 = (Object5*)&apArg2->m0->m20;
        if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendConsciousnessEvent

// @f4 0x140438240
namespace ns_TESObjectREFR_Events_RegisterForLimbCrippleEvent {
struct Object;
struct Owner;
Owner* QSource_TESLimbCrippleEvent(Object* object);
void BSTEventSource_TESLimbCrippleEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLimbCrippleEvent(Object* object)
{
    BSTEventSource_TESLimbCrippleEvent_RegisterSink(QSource_TESLimbCrippleEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForLimbCrippleEvent

// @f4 0x140438270
namespace ns_TESObjectREFR_Events_UnregisterForLimbCrippleEvent {
struct Object;
struct Owner;
Owner* QSource_TESLimbCrippleEvent(Object* object);
void BSTEventSource_TESLimbCrippleEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLimbCrippleEvent(Object* object)
{
    BSTEventSource_TESLimbCrippleEvent_UnregisterSink(QSource_TESLimbCrippleEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForLimbCrippleEvent

// @f4 0x1404382a0
namespace ns_TESObjectREFR_Events_SendLimbCrippleEvent {
void* QSource_TESLimbCrippleEvent(void* a, bool b, void** c, bool d);
void BSTEventSource_TESLimbCrippleEvent_Notify(void* obj, void* args);

void TESObjectREFR_Events_SendLimbCrippleEvent(void* a, bool b, void** c, bool d) {
    struct {
        void* ref;
        void* a;
        bool b;
        bool d;
    } args;

    void* first = *c;
    args.ref = first;
    if (first) {
        _InterlockedIncrement((long*)((char*)first + 0x28));
    }
    args.ref = first;
    args.a = a;
    args.b = b;
    args.d = d;

    void* obj = QSource_TESLimbCrippleEvent(a, b, c, d);
    BSTEventSource_TESLimbCrippleEvent_Notify(obj, &args);

    void* ref = args.ref;
    if (ref) {
        void* sub = (char*)ref + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }

    void* held = *c;
    if (held) {
        void* sub = (char*)held + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendLimbCrippleEvent

// @f4 0x140438340
namespace ns_TESObjectREFR_Events_RegisterForPickNewIdleEvent {
struct Object;
struct Owner;
Owner* QSource_TESPickNewIdleEvent(Object* object);
void BSTEventSource_TESPickNewIdleEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickNewIdleEvent(Object* object)
{
    BSTEventSource_TESPickNewIdleEvent_RegisterSink(QSource_TESPickNewIdleEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForPickNewIdleEvent

// @f4 0x140438370
namespace ns_TESObjectREFR_Events_UnregisterForPickNewIdleEvent {
struct Object;
struct Owner;
Owner* QSource_TESPickNewIdleEvent(Object* object);
void BSTEventSource_TESPickNewIdleEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(Object* object)
{
    BSTEventSource_TESPickNewIdleEvent_UnregisterSink(QSource_TESPickNewIdleEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForPickNewIdleEvent

// @f4 0x1404383a0
namespace ns_TESObjectREFR_Events_SendPickNewIdleEvent {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Event
{
    Object3* actor;
};

extern "C" void* QSource_TESPickNewIdleEvent(Object* object);
extern "C" void BSTEventSource_TESPickNewIdleEvent_Notify(void* source, const Event* event);

void TESObjectREFR_Events_SendPickNewIdleEvent(Object* aspActor)
{
    Object2* actor = aspActor->m0;
    Event event;
    event.actor = (Object3*)actor;
    if (actor != 0)
    {
        _InterlockedIncrement((long*)&actor->m28);
    }
    event.actor = (Object3*)actor;
    void* source = QSource_TESPickNewIdleEvent(aspActor);
    BSTEventSource_TESPickNewIdleEvent_Notify(source, &event);
    Object3* value = event.actor;
    if (value != 0)
    {
        Object4* sub = (Object4*)((uint8_t*)value + 0x20);
        long oldValue = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((oldValue - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_TESObjectREFR_Events_SendPickNewIdleEvent

// @f4 0x140438400
namespace ns_TESObjectREFR_Events_RegisterForOnPCDialogueTarget {
struct Object;
struct Owner;
Owner* QSource_TESOnPCDialogueTargetEvent(Object* object);
void BSTEventSource_TESOnPCDialogueTargetEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPCDialogueTarget(Object* object)
{
    BSTEventSource_TESOnPCDialogueTargetEvent_RegisterSink(QSource_TESOnPCDialogueTargetEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPCDialogueTarget

// @f4 0x140438430
namespace ns_TESObjectREFR_Events_UnregisterForOnPCDialogueTarget {
struct Object;
struct Owner;
Owner* QSource_TESOnPCDialogueTargetEvent(Object* object);
void BSTEventSource_TESOnPCDialogueTargetEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(Object* object)
{
    BSTEventSource_TESOnPCDialogueTargetEvent_UnregisterSink(QSource_TESOnPCDialogueTargetEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPCDialogueTarget

// @f4 0x1404384c0
namespace ns_TESObjectREFR_Events_RegisterForRadiationDamage {
struct Object;
struct Owner;
Owner* QSource_BGSRadiationDamageEvent(Object* object);
void BSTEventSource_BGSRadiationDamageEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForRadiationDamage(Object* object)
{
    BSTEventSource_BGSRadiationDamageEvent_RegisterSink(QSource_BGSRadiationDamageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForRadiationDamage

// @f4 0x1404384f0
namespace ns_TESObjectREFR_Events_UnregisterForRadiationDamage {
struct Object;
struct Owner;
Owner* QSource_BGSRadiationDamageEvent(Object* object);
void BSTEventSource_BGSRadiationDamageEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForRadiationDamage(Object* object)
{
    BSTEventSource_BGSRadiationDamageEvent_UnregisterSink(QSource_BGSRadiationDamageEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForRadiationDamage

// @f4 0x140438520
namespace ns_TESObjectREFR_Events_SendRadiationDamage {
struct ReferenceState {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectReference {
    unsigned char formState[0x20];
    ReferenceState reference;
};

struct ObjectPtr {
    ObjectReference* object;

    static ObjectReference* Retain(ObjectReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->reference.references);
        return object;
    }

    explicit ObjectPtr(const ObjectPtr& source) : object(source.object)
    {
        object = Retain(object);
    }

    void Release()
    {
        ObjectReference* retained = object;
        if (retained) {
            ReferenceState* state = &retained->reference;
            long remaining = _InterlockedExchangeAdd(&state->references, -1) - 1;
            if (!(remaining & 0x3ff))
                state->DeleteThis();
        }
    }
};

struct UpdateRequest {
    ObjectPtr reference;
    bool enabled;

    UpdateRequest(const ObjectPtr& source, bool value) : reference(source), enabled(value) {}
};

struct UpdateQueue;

extern "C" {
    UpdateQueue* QSource_BGSRadiationDamageEvent(const ObjectPtr*);
    void BSTEventSource_BGSRadiationDamageEvent_Notify(UpdateQueue*, UpdateRequest*);
}

void TESObjectREFR_Events_SendRadiationDamage(const ObjectPtr* reference, bool enabled)
{
    UpdateRequest request(*reference, enabled);
    UpdateQueue* queue = QSource_BGSRadiationDamageEvent(reference);
    BSTEventSource_BGSRadiationDamageEvent_Notify(queue, &request);
    request.reference.Release();
}
}   // namespace ns_TESObjectREFR_Events_SendRadiationDamage

// @f4 0x140438580
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerHealTeammate {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerHealTeammateEvent(Object* object);
void BSTEventSource_BGSOnPlayerHealTeammateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(Object* object)
{
    BSTEventSource_BGSOnPlayerHealTeammateEvent_RegisterSink(QSource_BGSOnPlayerHealTeammateEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerHealTeammate

// @f4 0x1404385b0
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerHealTeammateEvent(Object* object);
void BSTEventSource_BGSOnPlayerHealTeammateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(Object* object)
{
    BSTEventSource_BGSOnPlayerHealTeammateEvent_UnregisterSink(QSource_BGSOnPlayerHealTeammateEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate

// @f4 0x140438640
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCompanionDismiss(Object* object);
void BSTEventSource_BGSOnPlayerCompanionDismiss_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(Object* object)
{
    BSTEventSource_BGSOnPlayerCompanionDismiss_RegisterSink(QSource_BGSOnPlayerCompanionDismiss(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss

// @f4 0x140438670
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCompanionDismiss(Object* object);
void BSTEventSource_BGSOnPlayerCompanionDismiss_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(Object* object)
{
    BSTEventSource_BGSOnPlayerCompanionDismiss_UnregisterSink(QSource_BGSOnPlayerCompanionDismiss(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss

// @f4 0x140438700
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFallLongDistances(Object* object);
void BSTEventSource_BGSOnPlayerFallLongDistances_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(Object* object)
{
    BSTEventSource_BGSOnPlayerFallLongDistances_RegisterSink(QSource_BGSOnPlayerFallLongDistances(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance

// @f4 0x140438730
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFallLongDistances(Object* object);
void BSTEventSource_BGSOnPlayerFallLongDistances_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(Object* object)
{
    BSTEventSource_BGSOnPlayerFallLongDistances_UnregisterSink(QSource_BGSOnPlayerFallLongDistances(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance

// @f4 0x140438760
namespace ns_TESObjectREFR_Events_SendOnPlayerFallLongDistance {
uint64_t QSource_BGSOnPlayerFallLongDistances();
uint64_t BSTEventSource_BGSOnPlayerFallLongDistances_Notify(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendOnPlayerFallLongDistance(float arg1)
{
    float outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = QSource_BGSOnPlayerFallLongDistances();
    const uint64_t callResult2 = BSTEventSource_BGSOnPlayerFallLongDistances_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerFallLongDistance

// @f4 0x140438790
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModArmorWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_RegisterSink(QSource_BGSOnPlayerModArmorWeaponEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon

// @f4 0x1404387c0
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModArmorWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_UnregisterSink(QSource_BGSOnPlayerModArmorWeaponEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon

// @f4 0x1404387f0
namespace ns_TESObjectREFR_Events_SendOnPlayerModArmorWeapon {
uint64_t QSource_BGSOnPlayerModArmorWeaponEvent();
void BSTEventSource_BGSOnPlayerModArmorWeaponEvent_Notify(uint64_t object, uint64_t* values);

void TESObjectREFR_Events_SendOnPlayerModArmorWeapon(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = QSource_BGSOnPlayerModArmorWeaponEvent();
    BSTEventSource_BGSOnPlayerModArmorWeaponEvent_Notify(object, values);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerModArmorWeapon

// @f4 0x140438820
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerCreateRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCreateRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerCreateRobotEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerCreateRobotEvent_RegisterSink(QSource_BGSOnPlayerCreateRobotEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerCreateRobot

// @f4 0x140438850
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerCreateRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerCreateRobotEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerCreateRobotEvent_UnregisterSink(QSource_BGSOnPlayerCreateRobotEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot

// @f4 0x1404388e0
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerModRobotEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerModRobotEvent_RegisterSink(QSource_BGSOnPlayerModRobotEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerModRobot

// @f4 0x140438910
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModRobot {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerModRobotEvent(Object* object);
void BSTEventSource_BGSOnPlayerModRobotEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModRobot(Object* object)
{
    BSTEventSource_BGSOnPlayerModRobotEvent_UnregisterSink(QSource_BGSOnPlayerModRobotEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerModRobot

// @f4 0x140438940
namespace ns_TESObjectREFR_Events_SendOnPlayerModRobot {
// Queues a {reference, value} message with the manager from QSource_BGSOnPlayerModRobotEvent (BSTEventSource_BGSOnPlayerModRobotEvent_Notify), keeping a handle
// reference on the object for the message's lifetime. Real name unknown.

// src: RTTI (BSHandleRefObject: NiRefObject with the handle count in the upper bits of the refcount)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;   // 08
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    BSHandleRefObject handleRefObject;   // 20
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : object(rhs.object) { Attach(object); }
    void Attach(T* p) throw()
    {
        if (p)
            p->handleRefObject.IncRefCount();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }

    T* object;
};

struct RefMessage
{
    RefMessage(const NiPointer<TESObjectREFR>& ref, uint64_t value) : ref(ref), value(value) {}

    NiPointer<TESObjectREFR> ref;   // 00
    uint64_t value;                 // 08
};

struct MessageManager;
MessageManager* QSource_BGSOnPlayerModRobotEvent() throw();
void BSTEventSource_BGSOnPlayerModRobotEvent_Notify(MessageManager* manager, const RefMessage& message) throw();

void TESObjectREFR_Events_SendOnPlayerModRobot(const NiPointer<TESObjectREFR>& ref, uint64_t value)
{
    RefMessage message(ref, value);
    BSTEventSource_BGSOnPlayerModRobotEvent_Notify(QSource_BGSOnPlayerModRobotEvent(), message);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerModRobot

// @f4 0x1404389b0
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerFireWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFireWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerFireWeaponEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerFireWeaponEvent_RegisterSink(QSource_BGSOnPlayerFireWeaponEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerFireWeapon

// @f4 0x1404389e0
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerFireWeaponEvent(Object* object);
void BSTEventSource_BGSOnPlayerFireWeaponEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(Object* object)
{
    BSTEventSource_BGSOnPlayerFireWeaponEvent_UnregisterSink(QSource_BGSOnPlayerFireWeaponEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon

// @f4 0x140438a10
namespace ns_TESObjectREFR_Events_SendOnPlayerFireWeapon {
void* QSource_BGSOnPlayerFireWeaponEvent();
void BSTEventSource_BGSOnPlayerFireWeaponEvent_Notify(void* apThis, void** apValue);

void TESObjectREFR_Events_SendOnPlayerFireWeapon(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_BGSOnPlayerFireWeaponEvent_Notify(QSource_BGSOnPlayerFireWeaponEvent(), &pValue);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerFireWeapon

// @f4 0x140438a40
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerSwimming {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerSwimmingEvent(Object* object);
void BSTEventSource_BGSOnPlayerSwimmingEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerSwimming(Object* object)
{
    BSTEventSource_BGSOnPlayerSwimmingEvent_RegisterSink(QSource_BGSOnPlayerSwimmingEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerSwimming

// @f4 0x140438a70
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerSwimming {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerSwimmingEvent(Object* object);
void BSTEventSource_BGSOnPlayerSwimmingEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerSwimming(Object* object)
{
    BSTEventSource_BGSOnPlayerSwimmingEvent_UnregisterSink(QSource_BGSOnPlayerSwimmingEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerSwimming

// @f4 0x140438aa0
namespace ns_TESObjectREFR_Events_SendOnPlayerSwimming {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* QSource_BGSOnPlayerSwimmingEvent();
void BSTEventSource_BGSOnPlayerSwimmingEvent_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendOnPlayerSwimming()
{
    Scratch scratch;
    BSTEventSource_BGSOnPlayerSwimmingEvent_Notify(QSource_BGSOnPlayerSwimmingEvent(), &scratch);
}
}   // namespace ns_TESObjectREFR_Events_SendOnPlayerSwimming

// @f4 0x140438ad0
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerEnterVertibirdEvent(Object* object);
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(Object* object)
{
    BSTEventSource_BGSOnPlayerEnterVertibirdEvent_RegisterSink(QSource_BGSOnPlayerEnterVertibirdEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird

// @f4 0x140438b00
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerEnterVertibirdEvent(Object* object);
void BSTEventSource_BGSOnPlayerEnterVertibirdEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(Object* object)
{
    BSTEventSource_BGSOnPlayerEnterVertibirdEvent_UnregisterSink(QSource_BGSOnPlayerEnterVertibirdEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird

// @f4 0x140438b90
namespace ns_TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerUseWorkBenchEvent(Object* object);
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(Object* object)
{
    BSTEventSource_BGSOnPlayerUseWorkBenchEvent_RegisterSink(QSource_BGSOnPlayerUseWorkBenchEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench

// @f4 0x140438bc0
namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench {
struct Object;
struct Owner;
Owner* QSource_BGSOnPlayerUseWorkBenchEvent(Object* object);
void BSTEventSource_BGSOnPlayerUseWorkBenchEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(Object* object)
{
    BSTEventSource_BGSOnPlayerUseWorkBenchEvent_UnregisterSink(QSource_BGSOnPlayerUseWorkBenchEvent(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench

// @f4 0x140438c50
namespace ns_TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable {
struct Object;
struct Owner;
Owner* QSource_BGSOnSpeechChallengeAvailable(Object* object);
void BSTEventSource_BGSOnSpeechChallengeAvailable_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(Object* object)
{
    BSTEventSource_BGSOnSpeechChallengeAvailable_RegisterSink(QSource_BGSOnSpeechChallengeAvailable(object), object);
}
}   // namespace ns_TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable

// @f4 0x140438c80
namespace ns_TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable {
struct Object;
struct Owner;
Owner* QSource_BGSOnSpeechChallengeAvailable(Object* object);
void BSTEventSource_BGSOnSpeechChallengeAvailable_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(Object* object)
{
    BSTEventSource_BGSOnSpeechChallengeAvailable_UnregisterSink(QSource_BGSOnSpeechChallengeAvailable(object), object);
}
}   // namespace ns_TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable

// @f4 0x140438d20
namespace ns_TESObjectREFR_Events_lambda_d2827e7c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_d2827e7c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Events_lambda_d2827e7c_operator_call

// @f4 0x140438da0
namespace ns_TESObjectREFR_Events_lambda_3a83eca2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Events_lambda_3a83eca2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Events_lambda_3a83eca2_operator_call

// @f4 0x140438e30
namespace ns_TESObjectREFR_Events_lambda_af581309_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Events_lambda_af581309_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_af581309_operator_call

// @f4 0x140438e80
namespace ns_TESObjectREFR_Events_lambda_af581309_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_Events_lambda_af581309_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESObjectREFR_Events_lambda_af581309_helper_func_cdecl

// @f4 0x140438f00
namespace ns_TESObjectREFR_Events_lambda_07fd786c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectREFR_Events_lambda_07fd786c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_07fd786c_operator_call

// @f4 0x140438f20
namespace ns_TESObjectREFR_Events_lambda_07fd786c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectREFR_Events_lambda_07fd786c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESObjectREFR_Events_lambda_07fd786c_helper_func_cdecl

// @f4 0x140439f10
namespace ns_Find_BGSEventProcessedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSEventProcessedEvent>*, BSTEventSink<BGSEventProcessedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSEventProcessedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSEventProcessedEvent* a, const BSTEventSinkBGSEventProcessedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSEventProcessedEvent_ArrayEqualFunctor(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key, uint32_t start, BSTEventSinkBGSEventProcessedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSEventProcessedEvent_ArrayEqualFunctor

// @f4 0x140439f60
namespace ns_Find_BSTEventSink_BGSEventProcessedEvent {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSEventProcessedEvent(BSTEventSinkBGSEventProcessedEventPtrArray& array, BSTEventSinkBGSEventProcessedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSEventProcessedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSEventProcessedEvent

// @f4 0x140439fb0
namespace ns_Find_BGSLocationLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSLocationLoadedEvent>*, BSTEventSink<BGSLocationLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSLocationLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSLocationLoadedEvent* a, const BSTEventSinkBGSLocationLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSLocationLoadedEvent_ArrayEqualFunctor(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key, uint32_t start, BSTEventSinkBGSLocationLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSLocationLoadedEvent_ArrayEqualFunctor

// @f4 0x14043a000
namespace ns_Find_BSTEventSink_BGSLocationLoadedEvent {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSLocationLoadedEvent(BSTEventSinkBGSLocationLoadedEventPtrArray& array, BSTEventSinkBGSLocationLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSLocationLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSLocationLoadedEvent

// @f4 0x14043a050
namespace ns_Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTEventSink<BGSOnPlayerCompanionDismiss>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCompanionDismiss* a, const BSTEventSinkBGSOnPlayerCompanionDismiss* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key, uint32_t start, BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor

// @f4 0x14043a0a0
namespace ns_Find_BSTEventSink_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerCompanionDismiss(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& array, BSTEventSinkBGSOnPlayerCompanionDismiss*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerCompanionDismiss

// @f4 0x14043a0f0
namespace ns_Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTEventSink<BGSOnPlayerCreateRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCreateRobotEvent* a, const BSTEventSinkBGSOnPlayerCreateRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor

// @f4 0x14043a140
namespace ns_Find_BSTEventSink_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerCreateRobotEvent(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerCreateRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerCreateRobotEvent

// @f4 0x14043a190
namespace ns_Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* a, const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor

// @f4 0x14043a1e0
namespace ns_Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& array, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerEnterVertibirdEvent

// @f4 0x14043a230
namespace ns_Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTEventSink<BGSOnPlayerFallLongDistances>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFallLongDistances* a, const BSTEventSinkBGSOnPlayerFallLongDistances* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key, uint32_t start, BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerFallLongDistances_ArrayEqualFunctor

// @f4 0x14043a280
namespace ns_Find_BSTEventSink_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerFallLongDistances(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& array, BSTEventSinkBGSOnPlayerFallLongDistances*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerFallLongDistances

// @f4 0x14043a2d0
namespace ns_Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTEventSink<BGSOnPlayerFireWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFireWeaponEvent* a, const BSTEventSinkBGSOnPlayerFireWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor

// @f4 0x14043a320
namespace ns_Find_BSTEventSink_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerFireWeaponEvent(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerFireWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerFireWeaponEvent

// @f4 0x14043a370
namespace ns_Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTEventSink<BGSOnPlayerHealTeammateEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerHealTeammateEvent* a, const BSTEventSinkBGSOnPlayerHealTeammateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor

// @f4 0x14043a3c0
namespace ns_Find_BSTEventSink_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerHealTeammateEvent(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& array, BSTEventSinkBGSOnPlayerHealTeammateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerHealTeammateEvent

// @f4 0x14043a410
namespace ns_Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* a, const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor

// @f4 0x14043a460
namespace ns_Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& array, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerModArmorWeaponEvent

// @f4 0x14043a4b0
namespace ns_Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTEventSink<BGSOnPlayerModRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModRobotEvent* a, const BSTEventSinkBGSOnPlayerModRobotEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerModRobotEvent_ArrayEqualFunctor

// @f4 0x14043a500
namespace ns_Find_BSTEventSink_BGSOnPlayerModRobotEvent {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerModRobotEvent(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& array, BSTEventSinkBGSOnPlayerModRobotEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerModRobotEvent

// @f4 0x14043a550
namespace ns_Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTEventSink<BGSOnPlayerSwimmingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerSwimmingEvent* a, const BSTEventSinkBGSOnPlayerSwimmingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor

// @f4 0x14043a5a0
namespace ns_Find_BSTEventSink_BGSOnPlayerSwimmingEvent {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerSwimmingEvent(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& array, BSTEventSinkBGSOnPlayerSwimmingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerSwimmingEvent

// @f4 0x14043a5f0
namespace ns_Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* a, const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key, uint32_t start, BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor

// @f4 0x14043a640
namespace ns_Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& array, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnPlayerUseWorkBenchEvent

// @f4 0x14043a690
namespace ns_Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTEventSink<BGSOnSpeechChallengeAvailable>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnSpeechChallengeAvailable* a, const BSTEventSinkBGSOnSpeechChallengeAvailable* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key, uint32_t start, BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor

// @f4 0x14043a6e0
namespace ns_Find_BSTEventSink_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSOnSpeechChallengeAvailable(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& array, BSTEventSinkBGSOnSpeechChallengeAvailable*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSOnSpeechChallengeAvailable

// @f4 0x14043a730
namespace ns_Find_BGSRadiationDamageEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSRadiationDamageEvent>*, BSTEventSink<BGSRadiationDamageEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSRadiationDamageEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSRadiationDamageEvent* a, const BSTEventSinkBGSRadiationDamageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSRadiationDamageEvent_ArrayEqualFunctor(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key, uint32_t start, BSTEventSinkBGSRadiationDamageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRadiationDamageEvent_ArrayEqualFunctor

// @f4 0x14043a780
namespace ns_Find_BSTEventSink_BGSRadiationDamageEvent {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSRadiationDamageEvent(BSTEventSinkBGSRadiationDamageEventPtrArray& array, BSTEventSinkBGSRadiationDamageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSRadiationDamageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSRadiationDamageEvent

// @f4 0x14043a7d0
namespace ns_Find_HolotapeChatterEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeChatterEvent>*, BSTEventSink<HolotapeChatterEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeChatterEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeChatterEvent* a, const BSTEventSinkHolotapeChatterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_HolotapeChatterEvent_ArrayEqualFunctor(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key, uint32_t start, BSTEventSinkHolotapeChatterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HolotapeChatterEvent_ArrayEqualFunctor

// @f4 0x14043a820
namespace ns_Find_BSTEventSink_HolotapeChatterEvent {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_HolotapeChatterEvent(BSTEventSinkHolotapeChatterEventPtrArray& array, BSTEventSinkHolotapeChatterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeChatterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HolotapeChatterEvent

// @f4 0x14043a870
namespace ns_Find_HolotapePlayEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapePlayEvent>*, BSTEventSink<HolotapePlayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapePlayEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapePlayEvent* a, const BSTEventSinkHolotapePlayEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_HolotapePlayEvent_ArrayEqualFunctor(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key, uint32_t start, BSTEventSinkHolotapePlayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HolotapePlayEvent_ArrayEqualFunctor

// @f4 0x14043a8c0
namespace ns_Find_BSTEventSink_HolotapePlayEvent {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_HolotapePlayEvent(BSTEventSinkHolotapePlayEventPtrArray& array, BSTEventSinkHolotapePlayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapePlayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HolotapePlayEvent

// @f4 0x14043a910
namespace ns_Find_TESActivateEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActivateEvent>*, BSTEventSink<TESActivateEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActivateEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActivateEvent* a, const BSTEventSinkTESActivateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActivateEvent_ArrayEqualFunctor(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key, uint32_t start, BSTEventSinkTESActivateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActivateEvent_ArrayEqualFunctor

// @f4 0x14043a960
namespace ns_Find_BSTEventSink_TESActivateEvent {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActivateEvent(BSTEventSinkTESActivateEventPtrArray& array, BSTEventSinkTESActivateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActivateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActivateEvent

// @f4 0x14043a9b0
namespace ns_Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTEventSink<TESActiveEffectApplyRemoveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActiveEffectApplyRemoveEvent* a, const BSTEventSinkTESActiveEffectApplyRemoveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key, uint32_t start, BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor

// @f4 0x14043aa00
namespace ns_Find_BSTEventSink_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActiveEffectApplyRemoveEvent(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& array, BSTEventSinkTESActiveEffectApplyRemoveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActiveEffectApplyRemoveEvent

// @f4 0x14043aa50
namespace ns_Find_TESActorLocationChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActorLocationChangeEvent>*, BSTEventSink<TESActorLocationChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActorLocationChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActorLocationChangeEvent* a, const BSTEventSinkTESActorLocationChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESActorLocationChangeEvent_ArrayEqualFunctor(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key, uint32_t start, BSTEventSinkTESActorLocationChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESActorLocationChangeEvent_ArrayEqualFunctor

// @f4 0x14043aaa0
namespace ns_Find_BSTEventSink_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESActorLocationChangeEvent(BSTEventSinkTESActorLocationChangeEventPtrArray& array, BSTEventSinkTESActorLocationChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActorLocationChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESActorLocationChangeEvent

// @f4 0x14043aaf0
namespace ns_Find_TESBookReadEvent_ArrayEqualFunctor {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESBookReadEvent>*, BSTEventSink<TESBookReadEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESBookReadEventEqualFunctor {
    bool operator()(const BSTEventSinkTESBookReadEvent* a, const BSTEventSinkTESBookReadEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESBookReadEvent_ArrayEqualFunctor(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key, uint32_t start, BSTEventSinkTESBookReadEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESBookReadEvent_ArrayEqualFunctor

// @f4 0x14043ab40
namespace ns_Find_BSTEventSink_TESBookReadEvent {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESBookReadEvent(BSTEventSinkTESBookReadEventPtrArray& array, BSTEventSinkTESBookReadEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESBookReadEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESBookReadEvent

// @f4 0x14043ab90
namespace ns_Find_TESCellAttachDetachEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellAttachDetachEvent>*, BSTEventSink<TESCellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellAttachDetachEvent* a, const BSTEventSinkTESCellAttachDetachEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellAttachDetachEvent_ArrayEqualFunctor(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key, uint32_t start, BSTEventSinkTESCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellAttachDetachEvent_ArrayEqualFunctor

// @f4 0x14043abe0
namespace ns_Find_BSTEventSink_TESCellAttachDetachEvent {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellAttachDetachEvent(BSTEventSinkTESCellAttachDetachEventPtrArray& array, BSTEventSinkTESCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellAttachDetachEvent

// @f4 0x14043ac30
namespace ns_Find_TESCellFullyLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellFullyLoadedEvent>*, BSTEventSink<TESCellFullyLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellFullyLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellFullyLoadedEvent* a, const BSTEventSinkTESCellFullyLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellFullyLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key, uint32_t start, BSTEventSinkTESCellFullyLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellFullyLoadedEvent_ArrayEqualFunctor

// @f4 0x14043ac80
namespace ns_Find_BSTEventSink_TESCellFullyLoadedEvent {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellFullyLoadedEvent(BSTEventSinkTESCellFullyLoadedEventPtrArray& array, BSTEventSinkTESCellFullyLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellFullyLoadedEvent

// @f4 0x14043acd0
namespace ns_Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTEventSink<TESCellReadyToApplyDecalsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellReadyToApplyDecalsEvent* a, const BSTEventSinkTESCellReadyToApplyDecalsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key, uint32_t start, BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor

// @f4 0x14043ad20
namespace ns_Find_BSTEventSink_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCellReadyToApplyDecalsEvent(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& array, BSTEventSinkTESCellReadyToApplyDecalsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCellReadyToApplyDecalsEvent

// @f4 0x14043ad70
namespace ns_Find_TESCombatEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCombatEvent>*, BSTEventSink<TESCombatEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCombatEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCombatEvent* a, const BSTEventSinkTESCombatEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCombatEvent_ArrayEqualFunctor(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key, uint32_t start, BSTEventSinkTESCombatEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCombatEvent_ArrayEqualFunctor

// @f4 0x14043adc0
namespace ns_Find_BSTEventSink_TESCombatEvent {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCombatEvent(BSTEventSinkTESCombatEventPtrArray& array, BSTEventSinkTESCombatEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCombatEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCombatEvent

// @f4 0x14043ae10
namespace ns_Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTEventSink<TESCommandModeCompleteCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeCompleteCommandEvent* a, const BSTEventSinkTESCommandModeCompleteCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key, uint32_t start, BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor

// @f4 0x14043ae60
namespace ns_Find_BSTEventSink_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeCompleteCommandEvent(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& array, BSTEventSinkTESCommandModeCompleteCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeCompleteCommandEvent

// @f4 0x14043aeb0
namespace ns_Find_TESCommandModeEnterEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeEnterEvent>*, BSTEventSink<TESCommandModeEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeEnterEvent* a, const BSTEventSinkTESCommandModeEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeEnterEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key, uint32_t start, BSTEventSinkTESCommandModeEnterEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeEnterEvent_ArrayEqualFunctor

// @f4 0x14043af00
namespace ns_Find_BSTEventSink_TESCommandModeEnterEvent {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeEnterEvent(BSTEventSinkTESCommandModeEnterEventPtrArray& array, BSTEventSinkTESCommandModeEnterEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeEnterEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeEnterEvent

// @f4 0x14043af50
namespace ns_Find_TESCommandModeExitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeExitEvent>*, BSTEventSink<TESCommandModeExitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeExitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeExitEvent* a, const BSTEventSinkTESCommandModeExitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeExitEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key, uint32_t start, BSTEventSinkTESCommandModeExitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeExitEvent_ArrayEqualFunctor

// @f4 0x14043afa0
namespace ns_Find_BSTEventSink_TESCommandModeExitEvent {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeExitEvent(BSTEventSinkTESCommandModeExitEventPtrArray& array, BSTEventSinkTESCommandModeExitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeExitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeExitEvent

// @f4 0x14043aff0
namespace ns_Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTEventSink<TESCommandModeGiveCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeGiveCommandEvent* a, const BSTEventSinkTESCommandModeGiveCommandEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key, uint32_t start, BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESCommandModeGiveCommandEvent_ArrayEqualFunctor

// @f4 0x14043b040
namespace ns_Find_BSTEventSink_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESCommandModeGiveCommandEvent(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& array, BSTEventSinkTESCommandModeGiveCommandEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESCommandModeGiveCommandEvent

// @f4 0x14043b090
namespace ns_Find_TESConsciousnessEvent_ArrayEqualFunctor {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESConsciousnessEvent>*, BSTEventSink<TESConsciousnessEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESConsciousnessEventEqualFunctor {
    bool operator()(const BSTEventSinkTESConsciousnessEvent* a, const BSTEventSinkTESConsciousnessEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESConsciousnessEvent_ArrayEqualFunctor(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key, uint32_t start, BSTEventSinkTESConsciousnessEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESConsciousnessEvent_ArrayEqualFunctor

// @f4 0x14043b0e0
namespace ns_Find_BSTEventSink_TESConsciousnessEvent {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESConsciousnessEvent(BSTEventSinkTESConsciousnessEventPtrArray& array, BSTEventSinkTESConsciousnessEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESConsciousnessEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESConsciousnessEvent

// @f4 0x14043b130
namespace ns_Find_TESContainerChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESContainerChangedEvent>*, BSTEventSink<TESContainerChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESContainerChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESContainerChangedEvent* a, const BSTEventSinkTESContainerChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESContainerChangedEvent_ArrayEqualFunctor(BSTEventSinkTESContainerChangedEventPtrArray& array, BSTEventSinkTESContainerChangedEvent*& key, uint32_t start, BSTEventSinkTESContainerChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESContainerChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESContainerChangedEvent_ArrayEqualFunctor

// @f4 0x14043b180
namespace ns_Find_BSTEventSink_TESContainerChangedEvent {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESContainerChangedEvent(BSTEventSinkTESContainerChangedEventPtrArray& array, BSTEventSinkTESContainerChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESContainerChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESContainerChangedEvent

// @f4 0x14043b1d0
namespace ns_Find_TESDeathEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeathEvent>*, BSTEventSink<TESDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeathEvent* a, const BSTEventSinkTESDeathEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDeathEvent_ArrayEqualFunctor(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key, uint32_t start, BSTEventSinkTESDeathEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDeathEvent_ArrayEqualFunctor

// @f4 0x14043b220
namespace ns_Find_BSTEventSink_TESDeathEvent {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDeathEvent(BSTEventSinkTESDeathEventPtrArray& array, BSTEventSinkTESDeathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDeathEvent

// @f4 0x14043b270
namespace ns_Find_TESDeferredKillEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeferredKillEvent>*, BSTEventSink<TESDeferredKillEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeferredKillEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeferredKillEvent* a, const BSTEventSinkTESDeferredKillEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDeferredKillEvent_ArrayEqualFunctor(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key, uint32_t start, BSTEventSinkTESDeferredKillEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDeferredKillEvent_ArrayEqualFunctor

// @f4 0x14043b2c0
namespace ns_Find_BSTEventSink_TESDeferredKillEvent {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDeferredKillEvent(BSTEventSinkTESDeferredKillEventPtrArray& array, BSTEventSinkTESDeferredKillEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeferredKillEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDeferredKillEvent

// @f4 0x14043b310
namespace ns_Find_TESDestructionStageChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDestructionStageChangedEvent>*, BSTEventSink<TESDestructionStageChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDestructionStageChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDestructionStageChangedEvent* a, const BSTEventSinkTESDestructionStageChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDestructionStageChangedEvent_ArrayEqualFunctor(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key, uint32_t start, BSTEventSinkTESDestructionStageChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDestructionStageChangedEvent_ArrayEqualFunctor

// @f4 0x14043b360
namespace ns_Find_BSTEventSink_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDestructionStageChangedEvent(BSTEventSinkTESDestructionStageChangedEventPtrArray& array, BSTEventSinkTESDestructionStageChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDestructionStageChangedEvent

// @f4 0x14043b3b0
namespace ns_Find_TESEnterBleedoutEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterBleedoutEvent>*, BSTEventSink<TESEnterBleedoutEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterBleedoutEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterBleedoutEvent* a, const BSTEventSinkTESEnterBleedoutEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEnterBleedoutEvent_ArrayEqualFunctor(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key, uint32_t start, BSTEventSinkTESEnterBleedoutEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEnterBleedoutEvent_ArrayEqualFunctor

// @f4 0x14043b400
namespace ns_Find_BSTEventSink_TESEnterBleedoutEvent {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEnterBleedoutEvent(BSTEventSinkTESEnterBleedoutEventPtrArray& array, BSTEventSinkTESEnterBleedoutEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterBleedoutEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEnterBleedoutEvent

// @f4 0x14043b450
namespace ns_Find_TESEnterSneakingEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterSneakingEvent>*, BSTEventSink<TESEnterSneakingEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterSneakingEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterSneakingEvent* a, const BSTEventSinkTESEnterSneakingEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEnterSneakingEvent_ArrayEqualFunctor(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key, uint32_t start, BSTEventSinkTESEnterSneakingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEnterSneakingEvent_ArrayEqualFunctor

// @f4 0x14043b4a0
namespace ns_Find_BSTEventSink_TESEnterSneakingEvent {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEnterSneakingEvent(BSTEventSinkTESEnterSneakingEventPtrArray& array, BSTEventSinkTESEnterSneakingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterSneakingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEnterSneakingEvent

// @f4 0x14043b4f0
namespace ns_Find_TESEquipEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEquipEvent>*, BSTEventSink<TESEquipEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEquipEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEquipEvent* a, const BSTEventSinkTESEquipEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEquipEvent_ArrayEqualFunctor(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key, uint32_t start, BSTEventSinkTESEquipEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEquipEvent_ArrayEqualFunctor

// @f4 0x14043b540
namespace ns_Find_BSTEventSink_TESEquipEvent {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEquipEvent(BSTEventSinkTESEquipEventPtrArray& array, BSTEventSinkTESEquipEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEquipEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEquipEvent

// @f4 0x14043b590
namespace ns_Find_TESEscortWaitStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStartEvent>*, BSTEventSink<TESEscortWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStartEvent* a, const BSTEventSinkTESEscortWaitStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEscortWaitStartEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key, uint32_t start, BSTEventSinkTESEscortWaitStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEscortWaitStartEvent_ArrayEqualFunctor

// @f4 0x14043b5e0
namespace ns_Find_BSTEventSink_TESEscortWaitStartEvent {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEscortWaitStartEvent(BSTEventSinkTESEscortWaitStartEventPtrArray& array, BSTEventSinkTESEscortWaitStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEscortWaitStartEvent

// @f4 0x14043b630
namespace ns_Find_TESEscortWaitStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStopEvent>*, BSTEventSink<TESEscortWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStopEvent* a, const BSTEventSinkTESEscortWaitStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESEscortWaitStopEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key, uint32_t start, BSTEventSinkTESEscortWaitStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESEscortWaitStopEvent_ArrayEqualFunctor

// @f4 0x14043b680
namespace ns_Find_BSTEventSink_TESEscortWaitStopEvent {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESEscortWaitStopEvent(BSTEventSinkTESEscortWaitStopEventPtrArray& array, BSTEventSinkTESEscortWaitStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESEscortWaitStopEvent

// @f4 0x14043b6d0
namespace ns_Find_TESExitFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESExitFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key, uint32_t start, BSTEventSinkTESExitFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESExitFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043b720
namespace ns_Find_BSTEventSink_TESExitFurnitureEvent {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESExitFurnitureEvent(BSTEventSinkTESExitFurnitureEventPtrArray& array, BSTEventSinkTESExitFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESExitFurnitureEvent

// @f4 0x14043b770
namespace ns_Find_TESFormDeleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFormDeleteEvent_ArrayEqualFunctor(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key, uint32_t start, BSTEventSinkTESFormDeleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFormDeleteEvent_ArrayEqualFunctor

// @f4 0x14043b7c0
namespace ns_Find_BSTEventSink_TESFormDeleteEvent {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFormDeleteEvent(BSTEventSinkTESFormDeleteEventPtrArray& array, BSTEventSinkTESFormDeleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFormDeleteEvent

// @f4 0x14043b810
namespace ns_Find_TESFormIDRemapEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFormIDRemapEvent_ArrayEqualFunctor(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key, uint32_t start, BSTEventSinkTESFormIDRemapEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFormIDRemapEvent_ArrayEqualFunctor

// @f4 0x14043b860
namespace ns_Find_BSTEventSink_TESFormIDRemapEvent {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFormIDRemapEvent(BSTEventSinkTESFormIDRemapEventPtrArray& array, BSTEventSinkTESFormIDRemapEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFormIDRemapEvent

// @f4 0x14043b8b0
namespace ns_Find_TESFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key, uint32_t start, BSTEventSinkTESFurnitureEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043b900
namespace ns_Find_BSTEventSink_TESFurnitureEvent {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESFurnitureEvent(BSTEventSinkTESFurnitureEventPtrArray& array, BSTEventSinkTESFurnitureEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESFurnitureEvent

// @f4 0x14043b950
namespace ns_Find_TESGrabReleaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESGrabReleaseEvent_ArrayEqualFunctor(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key, uint32_t start, BSTEventSinkTESGrabReleaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESGrabReleaseEvent_ArrayEqualFunctor

// @f4 0x14043b9a0
namespace ns_Find_BSTEventSink_TESGrabReleaseEvent {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESGrabReleaseEvent(BSTEventSinkTESGrabReleaseEventPtrArray& array, BSTEventSinkTESGrabReleaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESGrabReleaseEvent

// @f4 0x14043b9f0
namespace ns_Find_TESInitScriptEvent_ArrayEqualFunctor {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESInitScriptEvent_ArrayEqualFunctor(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key, uint32_t start, BSTEventSinkTESInitScriptEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESInitScriptEvent_ArrayEqualFunctor

// @f4 0x14043ba40
namespace ns_Find_BSTEventSink_TESInitScriptEvent {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESInitScriptEvent(BSTEventSinkTESInitScriptEventPtrArray& array, BSTEventSinkTESInitScriptEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESInitScriptEvent

// @f4 0x14043ba90
namespace ns_Find_TESLimbCrippleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLimbCrippleEvent_ArrayEqualFunctor(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key, uint32_t start, BSTEventSinkTESLimbCrippleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLimbCrippleEvent_ArrayEqualFunctor

// @f4 0x14043bae0
namespace ns_Find_BSTEventSink_TESLimbCrippleEvent {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLimbCrippleEvent(BSTEventSinkTESLimbCrippleEventPtrArray& array, BSTEventSinkTESLimbCrippleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLimbCrippleEvent

// @f4 0x14043bb30
namespace ns_Find_TESLoadGameEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLoadGameEvent_ArrayEqualFunctor(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key, uint32_t start, BSTEventSinkTESLoadGameEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLoadGameEvent_ArrayEqualFunctor

// @f4 0x14043bb80
namespace ns_Find_BSTEventSink_TESLoadGameEvent {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLoadGameEvent(BSTEventSinkTESLoadGameEventPtrArray& array, BSTEventSinkTESLoadGameEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLoadGameEvent

// @f4 0x14043bbd0
namespace ns_Find_TESLocationClearedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLocationClearedEvent_ArrayEqualFunctor(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key, uint32_t start, BSTEventSinkTESLocationClearedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLocationClearedEvent_ArrayEqualFunctor

// @f4 0x14043bc20
namespace ns_Find_BSTEventSink_TESLocationClearedEvent {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLocationClearedEvent(BSTEventSinkTESLocationClearedEventPtrArray& array, BSTEventSinkTESLocationClearedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLocationClearedEvent

// @f4 0x14043bc70
namespace ns_Find_TESLockChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESLockChangedEvent_ArrayEqualFunctor(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key, uint32_t start, BSTEventSinkTESLockChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLockChangedEvent_ArrayEqualFunctor

// @f4 0x14043bcc0
namespace ns_Find_BSTEventSink_TESLockChangedEvent {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESLockChangedEvent(BSTEventSinkTESLockChangedEventPtrArray& array, BSTEventSinkTESLockChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESLockChangedEvent

// @f4 0x14043bd10
namespace ns_Find_TESMagicEffectApplyEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESMagicEffectApplyEvent_ArrayEqualFunctor(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key, uint32_t start, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESMagicEffectApplyEvent_ArrayEqualFunctor

// @f4 0x14043bd60
namespace ns_Find_BSTEventSink_TESMagicEffectApplyEvent {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESMagicEffectApplyEvent(BSTEventSinkTESMagicEffectApplyEventPtrArray& array, BSTEventSinkTESMagicEffectApplyEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESMagicEffectApplyEvent

// @f4 0x14043bdb0
namespace ns_Find_TESMagicWardHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESMagicWardHitEvent_ArrayEqualFunctor(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key, uint32_t start, BSTEventSinkTESMagicWardHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESMagicWardHitEvent_ArrayEqualFunctor

// @f4 0x14043be00
namespace ns_Find_BSTEventSink_TESMagicWardHitEvent {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESMagicWardHitEvent(BSTEventSinkTESMagicWardHitEventPtrArray& array, BSTEventSinkTESMagicWardHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESMagicWardHitEvent

// @f4 0x14043be50
namespace ns_Find_TESObjectLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key, uint32_t start, BSTEventSinkTESObjectLoadedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectLoadedEvent_ArrayEqualFunctor

// @f4 0x14043bea0
namespace ns_Find_BSTEventSink_TESObjectLoadedEvent {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESObjectLoadedEvent(BSTEventSinkTESObjectLoadedEventPtrArray& array, BSTEventSinkTESObjectLoadedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESObjectLoadedEvent

// @f4 0x14043bef0
namespace ns_Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key, uint32_t start, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFRTranslationEvent_ArrayEqualFunctor

// @f4 0x14043bf40
namespace ns_Find_BSTEventSink_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESObjectREFRTranslationEvent(BSTEventSinkTESObjectREFRTranslationEventPtrArray& array, BSTEventSinkTESObjectREFRTranslationEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESObjectREFRTranslationEvent

// @f4 0x14043bf90
namespace ns_Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key, uint32_t start, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESOnPCDialogueTargetEvent_ArrayEqualFunctor

// @f4 0x14043bfe0
namespace ns_Find_BSTEventSink_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESOnPCDialogueTargetEvent(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& array, BSTEventSinkTESOnPCDialogueTargetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESOnPCDialogueTargetEvent

// @f4 0x14043c030
namespace ns_Find_TESOpenCloseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESOpenCloseEvent_ArrayEqualFunctor(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key, uint32_t start, BSTEventSinkTESOpenCloseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESOpenCloseEvent_ArrayEqualFunctor

// @f4 0x14043c080
namespace ns_Find_BSTEventSink_TESOpenCloseEvent {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESOpenCloseEvent(BSTEventSinkTESOpenCloseEventPtrArray& array, BSTEventSinkTESOpenCloseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESOpenCloseEvent

// @f4 0x14043c0d0
namespace ns_Find_TESPackageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPackageEvent_ArrayEqualFunctor(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key, uint32_t start, BSTEventSinkTESPackageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPackageEvent_ArrayEqualFunctor

// @f4 0x14043c120
namespace ns_Find_BSTEventSink_TESPackageEvent {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPackageEvent(BSTEventSinkTESPackageEventPtrArray& array, BSTEventSinkTESPackageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPackageEvent

// @f4 0x14043c170
namespace ns_Find_TESPerkEntryRunEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPerkEntryRunEvent_ArrayEqualFunctor(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key, uint32_t start, BSTEventSinkTESPerkEntryRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPerkEntryRunEvent_ArrayEqualFunctor

// @f4 0x14043c1c0
namespace ns_Find_BSTEventSink_TESPerkEntryRunEvent {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPerkEntryRunEvent(BSTEventSinkTESPerkEntryRunEventPtrArray& array, BSTEventSinkTESPerkEntryRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPerkEntryRunEvent

// @f4 0x14043c210
namespace ns_Find_TESPickNewIdleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPickNewIdleEvent_ArrayEqualFunctor(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key, uint32_t start, BSTEventSinkTESPickNewIdleEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPickNewIdleEvent_ArrayEqualFunctor

// @f4 0x14043c260
namespace ns_Find_BSTEventSink_TESPickNewIdleEvent {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPickNewIdleEvent(BSTEventSinkTESPickNewIdleEventPtrArray& array, BSTEventSinkTESPickNewIdleEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPickNewIdleEvent

// @f4 0x14043c2b0
namespace ns_Find_TESPickpocketFailedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESPickpocketFailedEvent_ArrayEqualFunctor(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key, uint32_t start, BSTEventSinkTESPickpocketFailedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESPickpocketFailedEvent_ArrayEqualFunctor

// @f4 0x14043c300
namespace ns_Find_BSTEventSink_TESPickpocketFailedEvent {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESPickpocketFailedEvent(BSTEventSinkTESPickpocketFailedEventPtrArray& array, BSTEventSinkTESPickpocketFailedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESPickpocketFailedEvent

// @f4 0x14043c350
namespace ns_Find_TESQuestInitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestInitEvent_ArrayEqualFunctor(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key, uint32_t start, BSTEventSinkTESQuestInitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestInitEvent_ArrayEqualFunctor

// @f4 0x14043c3a0
namespace ns_Find_BSTEventSink_TESQuestInitEvent {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestInitEvent(BSTEventSinkTESQuestInitEventPtrArray& array, BSTEventSinkTESQuestInitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestInitEvent

// @f4 0x14043c3f0
namespace ns_Find_TESQuestStageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStageEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key, uint32_t start, BSTEventSinkTESQuestStageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStageEvent_ArrayEqualFunctor

// @f4 0x14043c440
namespace ns_Find_BSTEventSink_TESQuestStageEvent {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStageEvent(BSTEventSinkTESQuestStageEventPtrArray& array, BSTEventSinkTESQuestStageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStageEvent

// @f4 0x14043c490
namespace ns_Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key, uint32_t start, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStageItemDoneEvent_ArrayEqualFunctor

// @f4 0x14043c4e0
namespace ns_Find_BSTEventSink_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStageItemDoneEvent(BSTEventSinkTESQuestStageItemDoneEventPtrArray& array, BSTEventSinkTESQuestStageItemDoneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStageItemDoneEvent

// @f4 0x14043c530
namespace ns_Find_TESQuestStartStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESQuestStartStopEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key, uint32_t start, BSTEventSinkTESQuestStartStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStartStopEvent_ArrayEqualFunctor

// @f4 0x14043c580
namespace ns_Find_BSTEventSink_TESQuestStartStopEvent {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESQuestStartStopEvent(BSTEventSinkTESQuestStartStopEventPtrArray& array, BSTEventSinkTESQuestStartStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestStartStopEvent

// @f4 0x14043c5d0
namespace ns_Find_TESResetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESResetEvent_ArrayEqualFunctor(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key, uint32_t start, BSTEventSinkTESResetEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResetEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESResetEvent_ArrayEqualFunctor

// @f4 0x14043c620
namespace ns_Find_BSTEventSink_TESResetEvent {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESResetEvent(BSTEventSinkTESResetEventPtrArray& array, BSTEventSinkTESResetEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESResetEvent

// @f4 0x14043c670
namespace ns_Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTEventSink<TESResolveNPCTemplatesEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResolveNPCTemplatesEvent* a, const BSTEventSinkTESResolveNPCTemplatesEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key, uint32_t start, BSTEventSinkTESResolveNPCTemplatesEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESResolveNPCTemplatesEvent_ArrayEqualFunctor

// @f4 0x14043c6c0
namespace ns_Find_BSTEventSink_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESResolveNPCTemplatesEvent(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& array, BSTEventSinkTESResolveNPCTemplatesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESResolveNPCTemplatesEvent

// @f4 0x14043c710
namespace ns_Find_TESSceneActionEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSceneActionEvent_ArrayEqualFunctor(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key, uint32_t start, BSTEventSinkTESSceneActionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSceneActionEvent_ArrayEqualFunctor

// @f4 0x14043c760
namespace ns_Find_BSTEventSink_TESSceneActionEvent {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSceneActionEvent(BSTEventSinkTESSceneActionEventPtrArray& array, BSTEventSinkTESSceneActionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSceneActionEvent

// @f4 0x14043c7b0
namespace ns_Find_TESSceneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSceneEvent_ArrayEqualFunctor(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key, uint32_t start, BSTEventSinkTESSceneEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSceneEvent_ArrayEqualFunctor

// @f4 0x14043c800
namespace ns_Find_BSTEventSink_TESSceneEvent {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSceneEvent(BSTEventSinkTESSceneEventPtrArray& array, BSTEventSinkTESSceneEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSceneEvent

// @f4 0x14043c850
namespace ns_Find_TESScenePhaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESScenePhaseEvent_ArrayEqualFunctor(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key, uint32_t start, BSTEventSinkTESScenePhaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESScenePhaseEvent_ArrayEqualFunctor

// @f4 0x14043c8a0
namespace ns_Find_BSTEventSink_TESScenePhaseEvent {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESScenePhaseEvent(BSTEventSinkTESScenePhaseEventPtrArray& array, BSTEventSinkTESScenePhaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESScenePhaseEvent

// @f4 0x14043c8f0
namespace ns_Find_TESSellEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSellEvent_ArrayEqualFunctor(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key, uint32_t start, BSTEventSinkTESSellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSellEvent_ArrayEqualFunctor

// @f4 0x14043c940
namespace ns_Find_BSTEventSink_TESSellEvent {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSellEvent(BSTEventSinkTESSellEventPtrArray& array, BSTEventSinkTESSellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSellEvent

// @f4 0x14043c990
namespace ns_Find_TESSleepStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSleepStartEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key, uint32_t start, BSTEventSinkTESSleepStartEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSleepStartEvent_ArrayEqualFunctor

// @f4 0x14043c9e0
namespace ns_Find_BSTEventSink_TESSleepStartEvent {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSleepStartEvent(BSTEventSinkTESSleepStartEventPtrArray& array, BSTEventSinkTESSleepStartEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSleepStartEvent

// @f4 0x14043ca30
namespace ns_Find_TESSleepStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSleepStopEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key, uint32_t start, BSTEventSinkTESSleepStopEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSleepStopEvent_ArrayEqualFunctor

// @f4 0x14043ca80
namespace ns_Find_BSTEventSink_TESSleepStopEvent {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSleepStopEvent(BSTEventSinkTESSleepStopEventPtrArray& array, BSTEventSinkTESSleepStopEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSleepStopEvent

// @f4 0x14043cad0
namespace ns_Find_TESSpellCastEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSpellCastEvent_ArrayEqualFunctor(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key, uint32_t start, BSTEventSinkTESSpellCastEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSpellCastEvent_ArrayEqualFunctor

// @f4 0x14043cb20
namespace ns_Find_BSTEventSink_TESSpellCastEvent {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSpellCastEvent(BSTEventSinkTESSpellCastEventPtrArray& array, BSTEventSinkTESSpellCastEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSpellCastEvent

// @f4 0x14043cb70
namespace ns_Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key, uint32_t start, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESSwitchRaceCompleteEvent_ArrayEqualFunctor

// @f4 0x14043cbc0
namespace ns_Find_BSTEventSink_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESSwitchRaceCompleteEvent(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& array, BSTEventSinkTESSwitchRaceCompleteEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESSwitchRaceCompleteEvent

// @f4 0x14043cc10
namespace ns_Find_TESTopicInfoEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTopicInfoEvent_ArrayEqualFunctor(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key, uint32_t start, BSTEventSinkTESTopicInfoEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTopicInfoEvent_ArrayEqualFunctor

// @f4 0x14043cc60
namespace ns_Find_BSTEventSink_TESTopicInfoEvent {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTopicInfoEvent(BSTEventSinkTESTopicInfoEventPtrArray& array, BSTEventSinkTESTopicInfoEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTopicInfoEvent
