// Functions of shared/ai/BGSPackageDataObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>

// @f4 0x1406ae3c0
namespace ns_BGSPackageDataObjectList_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPackageDataObjectList_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_3763db3e_ctor

// @f4 0x1406ae3e0
namespace ns_BGSPackageDataObjectList_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSPackageDataObjectList_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSPackageDataObjectList_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_3763db3e_operator_call

// @f4 0x1406ae420
namespace ns_BGSPackageDataObjectList_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSPackageDataObjectList_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_3917b636_ctor

// @f4 0x1406ae430
namespace ns_BGSPackageDataObjectList_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataObjectList_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_3917b636_operator_call

// @f4 0x1406ae480
namespace ns_BGSPackageDataObjectList_lambda_4b841932_operator_call {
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

bool BGSPackageDataObjectList_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_4b841932_operator_call

// @f4 0x1406ae4e0
namespace ns_BGSPackageDataObjectList_lambda_2e8a726a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageDataObjectList_lambda_2e8a726a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_2e8a726a_operator_call

// @f4 0x1406ae510
namespace ns_BGSPackageDataObjectList_lambda_dfde4147_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageDataObjectList_lambda_dfde4147_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_dfde4147_operator_call

// @f4 0x1406ae530
namespace ns_ObjectListItem_dtor {
extern float fAIDistanceRadiusMinLocation_uValue_str;

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData {
public:
    virtual ~IPackageData() {}
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};
struct ObjectHandle {
    unsigned int handle;
    ObjectHandle &operator=(const ObjectHandle &rhs) { handle = rhs.handle; return *this; }
};
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;
class ObjectListItem : public IAITarget {
public:
    ObjectHandle hRef;
    void *pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
    virtual ~ObjectListItem();
};

// src: PC_PDB_2019 0x1406ae530
ObjectListItem::~ObjectListItem()
{
    hRef = BSUntypedPointerHandle_21_5_hNull;
    pObject = 0;
    iAmount = 0;
    uiAcquireType = 0xffffffff;
    fSortDist = 0.0f;
    fRadius = fAIDistanceRadiusMinLocation_uValue_str;
}
}   // namespace ns_ObjectListItem_dtor

// @f4 0x1406ae6c0
namespace ns_ObjectListItem_IsRefAtLocation {
// src: PC_PDB_2019 0x1406ae6c0
// ObjectListItem::IsRefAtLocation, virtual slot 3.

class TESObjectREFR;
class AIWorldLocationContext;

struct BSHandleRefObject {
    void** m_vtable;          // +0x00
    volatile long m_refCount; // +0x08
};

struct RefHolder {
    char pad0[0x20];
    BSHandleRefObject m_refObject; // +0x20
    char pad1[0xF6];
    unsigned char eModelState;     // +0x116
    char pad2[0xA0];
};

struct SmartPtr {
    RefHolder* m_pObject;
    SmartPtr() : m_pObject(0) {}
    ~SmartPtr() throw() {}
    operator RefHolder*() const throw() { return m_pObject; }
};

static inline void releaseRefr(RefHolder* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

bool ResolveHandle(const unsigned int* handle, SmartPtr& out);

class TESObjectREFR {
public:
    float GetRadius() const throw();
};
namespace BGSAIWorldLocationUtils {
    bool IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius) throw();
}

class ObjectListItem {
public:
    char pad0[8];              // implicit vptr occupies 0..8
    unsigned int hRef;         // +0x10
    char pad1[4];
    void* pObject;             // +0x18
    int iAmount;               // +0x20
    unsigned int uiAcquireType;
    float fSortDist;           // +0x28
    float fRadius;             // +0x2c
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const throw();
};

class AIWorldLocationContext {
public:
    TESObjectREFR* rUser;      // +0
    char pad0[0x10 - 8];
};

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" { extern const float fAIDistanceRadiusMinLocation_uValue_str; }

struct RefGuard {
    RefHolder* p;
    explicit RefGuard(RefHolder* r) : p(r) {}
    ~RefGuard() throw() { if (p) releaseRefr(p); }
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x70; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

// src: PC_PDB_2019 0x1406ae6c0
bool ObjectListItem::IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const throw()
{
    AutoAllocContext ctx;

    SmartPtr spref;
    ResolveHandle(&hRef, spref);

    if (!spref.m_pObject) {
        RefHolder* user = (RefHolder*)arContext.rUser;
        if (user) {
            _InterlockedIncrement(&user->m_refObject.m_refCount);
            spref.m_pObject = user;
        } else {
            return false;
        }
    }

    RefGuard guard(spref.m_pObject);

    float radius = fRadius;
    if (!(radius > 0.0f)) {
        radius = fAIDistanceRadiusMinLocation_uValue_str;
        RefHolder* cond = (*(unsigned char*)((char*)guard.p + 0x1a) == 0x41) ? guard.p : 0;
        if (cond)
            radius += ((TESObjectREFR*)guard.p)->GetRadius();
    }

    return BGSAIWorldLocationUtils::IsRefAtLocationRef(*(TESObjectREFR*)guard.p, *apThatRef, radius);
}
}   // namespace ns_ObjectListItem_IsRefAtLocation

// @f4 0x1406ae7e0
namespace ns_ObjectListItem_GetRefOrContainer {
// ObjectListItem_GetRefOrContainer: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t handle;  // 10

    Handle ObjectListItem_GetRefOrContainer();
};

Handle Object::ObjectListItem_GetRefOrContainer()
{
    return Handle(handle);
}
}   // namespace ns_ObjectListItem_GetRefOrContainer

// @f4 0x1406ae7f0
namespace ns_ObjectListItem_GetObjectA {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    __declspec(nothrow) virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: modding community (TESObjectREFR::baseForm at +0xE0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char unk030[0xE0 - 0x30];
    TESForm* baseForm;  // E0
};

// src: modding community (ObjectRefHandle, a 32-bit handle into the reference table)
class ObjectRefHandle
{
public:
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& a_handle, NiPointer<TESObjectREFR>& a_refOut) throw();  // LookupReferenceByHandle

// src: RTTI (ObjectListItem : IAITarget, IPackageData); slot 4 gives the target's handle, slot 5 its base object
class ObjectListItem
{
public:
    virtual ~ObjectListItem();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual const ObjectRefHandle& GetTargetHandle(ObjectRefHandle& a_handleOut, void* a_context);
    virtual TESForm* GetTargetBaseObject(void* a_context);

    void* packageData;          // 08
    void* list;                 // 10
    TESForm* baseObject;        // 18
};

// reasoned name: returns the cached base object, else the base form of the target reference
TESForm* ObjectListItem::GetTargetBaseObject(void* a_context)
{
    TESForm* base = baseObject;
    if (!base) {
        ObjectRefHandle handle;
        const ObjectRefHandle& target = GetTargetHandle(handle, a_context);
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(target, ref);
        if (ref) {
            base = ref->baseForm;
        }
    }
    return base;
}
}   // namespace ns_ObjectListItem_GetObjectA

// @f4 0x1406ae860
namespace ns_ObjectListItem_GetAcquireType {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[36];
    int value;
};

// Reads the value through argument 1.
int ObjectListItem_GetAcquireType(Owner* p) { return p->value; }
}   // namespace ns_ObjectListItem_GetAcquireType

// @f4 0x1406ae870
namespace ns_ObjectListItem_IsValidTarget {
class DispatchInterface_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

bool ObjectListItem_IsValidTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0xe0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_10*>(arg1)->Invoke();
    return value2 == callResult1;
}
}   // namespace ns_ObjectListItem_IsValidTarget

// @f4 0x1406ae8a0
namespace ns_ObjectListItem_GetHasFurtherTargets {
// Always false (a trivial override).
bool ObjectListItem_GetHasFurtherTargets()
{
    return false;
}
}   // namespace ns_ObjectListItem_GetHasFurtherTargets

// @f4 0x1406ae8b0
namespace ns_ObjectListItem_AdvanceToNextTarget {
// Does nothing (an empty override or callback).
void ObjectListItem_AdvanceToNextTarget()
{
}
}   // namespace ns_ObjectListItem_AdvanceToNextTarget

// @f4 0x1406ae8c0
namespace ns_ObjectListItem_GetCount {
struct Object
{
    uint8_t unk00[0x20];
    uint32_t value; // 0x20
};

// Returns the 32-bit field at offset 0x20.
uint32_t ObjectListItem_GetCount(const Object* object)
{
    return object->value;
}
}   // namespace ns_ObjectListItem_GetCount

// @f4 0x1406ae8d0
namespace ns_ObjectListItem_Validate {
class TESForm;
class TESObjectREFR;
class TESFile;
class BGSPackageDataValidationContext;

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner) = 0;
    virtual void Load(TESFile* file) = 0;
    virtual void CopyFrom(IPackageData* source) = 0;
    virtual bool Compare(const IPackageData* other) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext& context) const = 0;
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    enum { kIndexMask = (1u << IndexBits) - 1, kAgeMask = ((1u << AgeBits) - 1) << IndexBits,
           kInUse = 1u << (IndexBits + AgeBits) };
    uint32_t value;
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class Object, class Handle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    UntypedHandle handle;
    BSHandleRefObject* object;
};
extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class Object, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<Object, UntypedHandle>& handle)
    {
        const uint32_t index = handle.value & UntypedHandle::kIndexMask;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.handle.value & UntypedHandle::kInUse) &&
            ((handle.value ^ entry.handle.value) & UntypedHandle::kAgeMask) == 0)
            return entry.object->HandleIndex() == index;
        return false;
    }
};

class ObjectListItem : public IAITarget {
public:
    virtual bool Validate(BGSPackageDataValidationContext& context) const;
private:
    BSPointerHandle<TESObjectREFR, UntypedHandle> reference;
    TESForm* baseObject;
    int count;
    uint32_t priority;
    float sortValue;
    float radius;
};

// src: PC_PDB_2019 0x1406ae8d0
bool ObjectListItem::Validate(BGSPackageDataValidationContext&) const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(reference);
}
}   // namespace ns_ObjectListItem_Validate

// @f4 0x1406ae920
namespace ns_ObjectListItem_QType {
extern void* kPackageDataObjectListTypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03000.
void* ObjectListItem_QType()
{
    return &kPackageDataObjectListTypeName;
}
}   // namespace ns_ObjectListItem_QType

// @f4 0x1406ae930
namespace ns_ObjectListItem_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};

// The default search radius.  src: reasoned (.data)
extern float fAIDistanceRadiusMinLocation_uValue_str;

// A place an AI package can go to.  src: modding community (Buffout 4 PDB, name)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The data of an AI package.  src: modding community (Buffout 4 PDB, name)
class IPackageData {
public:
    virtual ~IPackageData();
};

// One object an actor package can pick from a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ObjectListItem : public IAIWorldLocationHandle, public IPackageData {
public:
    ObjectListItem();

    ~ObjectListItem();
    ObjectRefHandle ref;
    void* form;
    uint32_t count;
    int32_t index;
    uint32_t flags;
    float radius;
};

// src: modding community (Buffout 4 PDB)
ObjectListItem::ObjectListItem() : form(0), count(1), index(-1), flags(0), radius(fAIDistanceRadiusMinLocation_uValue_str)
{
}
}   // namespace ns_ObjectListItem_ctor

// @f4 0x1406ae980
namespace ns_ObjectListItem_operator_lt {
struct Value
{
    char reserved1[36];
    uint32_t component1;
    float component2;
};

bool ObjectListItem_operator_lt(const Value& left, const Value& right)
{
    if (left.component1 != right.component1)
        return left.component1 < right.component1;
    return !(left.component2 >= right.component2);
}
}   // namespace ns_ObjectListItem_operator_lt

// @f4 0x1406ae9b0
namespace ns_ObjectListItem_operator_le {
struct Value
{
    char reserved1[36];
    uint32_t component1;
    float component2;
};

bool ObjectListItem_operator_le(const Value& left, const Value& right)
{
    if (left.component1 != right.component1)
        return left.component1 <= right.component1;
    return !(left.component2 > right.component2);
}
}   // namespace ns_ObjectListItem_operator_le

// @f4 0x1406aeb60
namespace ns_ObjectListItem_SaveGame {
class HandleManager;
class ObjectListItem;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

private:
    friend class ObjectListItem;

    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class TESBoundObject : public TESForm {};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class ObjectListItem;
    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class ObjectListItem;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

class ObjectListItem : public IAITarget {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const override;

private:
    BSPointerHandle<TESObjectREFR> hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

static_assert(sizeof(ObjectListItem) == 0x28, "Object list item layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");

// src: PC_PDB_2019 0x1406aeb60
void ObjectListItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<TESObjectREFR> spRef = { nullptr };
        BSPointerHandle<TESObjectREFR> handle = hRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);

        TESObjectREFR* reference = spRef.object;
        apSaveGameBuffer->SaveFormID(reference, 0);
        if (reference) {
            BSHandleRefObject* referencedObject = reference;
            if (((_InterlockedExchangeAdd(&referencedObject->refCountAndHandle, -1) - 1) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    apSaveGameBuffer->SaveFormID(pObject, 0);

    {
        const int value = iAmount;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned int*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const unsigned int value = uiAcquireType;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned unsigned int*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fSortDist;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }
}
}   // namespace ns_ObjectListItem_SaveGame

// @f4 0x1406aec90
namespace ns_ObjectListItem_LoadGame {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct SaveStream;
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveStream* stream, void* header);
void BGSLoadGameBuffer_LoadFormID(SaveStream* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* value, uint32_t size, uint32_t alignment);

struct PlacedObjectData {
    void ObjectListItem_LoadGame(SaveStream* stream);

    uint64_t unk00;
    uint8_t header[8];
    TESBoundObject* object;
    float values[4];
};

// Loads the object reference and its four values from a save.
void PlacedObjectData::ObjectListItem_LoadGame(SaveStream* stream) {
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, header);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(stream, &formID);
        object = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(formID));
    }
    BGSLoadGameBuffer_LoadDataEndian(stream, &values[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &values[1], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &values[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &values[3], 4, 4);
}
}   // namespace ns_ObjectListItem_LoadGame

// @f4 0x1406aed60
namespace ns_ObjectListItem_InitLoadGame {
// Does nothing (an empty override or callback).
void ObjectListItem_InitLoadGame()
{
}
}   // namespace ns_ObjectListItem_InitLoadGame

// @f4 0x1406aed70
namespace ns_ObjectListIterInterface_Begin {
struct SourceObject
{
    uint8_t unk00[0x20];
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct ContainerObject
{
    void* vtable;
    uint8_t unk08[0x28];
    uint32_t unk30;
};

extern "C" uint64_t* ObjectListIterInterface_Begin(ContainerObject* self, uint64_t* dest)
{
    ContainerObject* pSelf = self;
    SourceObject* pObj = (SourceObject*)*(void**)pSelf;

    if (pObj->unk30 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t val = pObj->unk20;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_ObjectListIterInterface_Begin

// @f4 0x1406aeda0
namespace ns_ObjectListIterInterface_End {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	unsigned __int64 u20;
	char pad28[0x8];
	unsigned int u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* ObjectListIterInterface_End(Object* apThis, Arg1* apArg1)
{
	if (!apThis->p0->u30)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)apThis->p0->u30 * 3) << 4) + apThis->p0->u20;
	return apArg1;
}
}   // namespace ns_ObjectListIterInterface_End

// @f4 0x1406aedd0
namespace ns_BGSPackageDataObjectList_Copy {
extern unsigned char IPackageData_RTTI_Type_Descriptor[];
extern unsigned char BGSPackageDataObjectList_RTTI_Type_Descriptor[];

struct BGSPackageDataObjectList;
struct IPackageData;

extern "C" {
    BGSPackageDataObjectList* RTDynamicCast(const IPackageData* apSource, int vfDelta, const void* pSrcType, const void* pTargetType, int isReference);
    void BSTArray_CopyTo_ObjectListItem(void* pSrcArray, void* pDstArray);
}

// Layout of BGSPackageDataObjectList
struct BGSPackageDataObjectList {
    void* vtblLocation;               // 0x00
    void* vtblPackage;                // 0x08
    uint64_t nameAndFlags;            // 0x10
    void* iterInterface;              // 0x18
    BSTArrayHeapAllocator arrayAlloc; // 0x20
    BSTArrayBase arrayBase;           // 0x30
    uint32_t pad34;                   // 0x34
    float fRadius;                    // 0x38
};

// Layout from IPackageData subobject (+8)
struct IPackageData {
    void* vtblPackage;                // 0x00 (+0x08)
    uint64_t nameAndFlags;            // 0x08 (+0x10)
    void* iterInterface;              // 0x10 (+0x18)
    BSTArrayHeapAllocator arrayAlloc; // 0x18 (+0x20)
    BSTArrayBase arrayBase;           // 0x28 (+0x30)
    uint32_t pad2C;                   // 0x2C (+0x34)
    float fRadius;                    // 0x30 (+0x38)
};

// src: PDB 1.10.155  BGSPackageDataObjectList::Copy
void BGSPackageDataObjectList_Copy(IPackageData* thisPtr, const IPackageData* apSource)
{
    BGSPackageDataObjectList* source = RTDynamicCast(apSource, 0, IPackageData_RTTI_Type_Descriptor, BGSPackageDataObjectList_RTTI_Type_Descriptor, 0);
    if (source != nullptr)
    {
        BSTArray_CopyTo_ObjectListItem(&source->arrayAlloc, &thisPtr->arrayAlloc);
        thisPtr->fRadius = source->fRadius;
    }
}
}   // namespace ns_BGSPackageDataObjectList_Copy

// @f4 0x1406aeee0
namespace ns_BGSPackageDataObjectList_Load {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class IAITarget
{
public:
    virtual ~IAITarget();
};

class IPackageData
{
public:
    virtual void Load(TESFile* file) = 0;
};

template <class T>
class BGSNamedPackageData : public T, public IPackageData
{
public:
    void Load(TESFile* file) override;

private:
    const char* name;
};

struct ObjectListItem;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    void Load(TESFile* file) override;

private:
    void* typeCheck;
    BSTArray<ObjectListItem> objects;
    float value;
};

// src: PC_PDB_2019 0x1406aeee0
void BGSPackageDataObjectList::Load(TESFile* file)
{
    BGSNamedPackageData<IAITarget>::Load(file);
    if (file->GetTESChunk() == kCNAM) {
        float chunkValue;
        memset(&chunkValue, 0, sizeof(chunkValue));
        file->GetChunkData(&chunkValue, sizeof(chunkValue));
        file->NextChunk();
        value = chunkValue;
    }
}
}   // namespace ns_BGSPackageDataObjectList_Load

// @f4 0x1406aef40
namespace ns_BGSPackageDataObjectList_InitItem {
// src: RTTI .?AVBGSPackageDataObjectList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataObjectList {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void BGSPackageDataObjectList_InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataObjectList::InitItem()
{
}
}   // namespace ns_BGSPackageDataObjectList_InitItem

// @f4 0x1406af110
namespace ns_BGSPackageDataObjectList_Validate {
// src: PC_PDB_2019 BGSPackageDataValidationContext
class BGSPackageDataValidationContext;

struct PackageDataEntry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(BGSPackageDataValidationContext& arContext);
};

struct Object {
    uint64_t unk00;
    PackageDataEntry entry;
    char unk10[0x20];
};

struct ObjectListRange {
    ObjectListRange(const BSTArrayHeapAllocator& arAllocator, const BSTArrayBase& arBase)
    {
        first = last = 0;
        if (arBase.size) {
            first = static_cast<Object*>(arAllocator.data);
            last = first + arBase.size;
        }
    }

    Object* first;
    Object* last;
};

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BGSPackageDataObjectList {
public:
    virtual bool Validate(BGSPackageDataValidationContext& arContext) const;

    char unk08[0x10];
    ObjectArray Array;
};

// src: PC_PDB_2019 0x1406af110
bool BGSPackageDataObjectList::Validate(BGSPackageDataValidationContext& arContext) const
{
    ObjectListRange range(Array.allocator, Array.base);
    bool result = false;
    for (Object* it = range.first; it != range.last; ++it) {
        if (it->entry.unk28(arContext)) {
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSPackageDataObjectList_Validate

// @f4 0x1406af360
namespace ns_BGSPackageDataObjectList_GetRefOrContainer {
extern int32_t BSUntypedPointerHandle_21_5_hNull;

struct Link {
    uint8_t pad0[0x10];
    int32_t value;
};

struct Object {
    uint8_t pad0[0x20];
    Link* link;
    uint8_t pad28[0x8];
    int32_t flag;
};

int32_t* BGSPackageDataObjectList_GetRefOrContainer(Object* object, int32_t* result)
{
    int32_t* source;
    if (object->flag == 0) {
        source = &BSUntypedPointerHandle_21_5_hNull;
    } else {
        source = &object->link->value;
    }
    *result = *source;
    return result;
}
}   // namespace ns_BGSPackageDataObjectList_GetRefOrContainer

// @f4 0x1406af410
namespace ns_BGSPackageDataObjectList_GetAcquireType {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct SubStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" int32_t BGSPackageDataObjectList_GetAcquireType(TargetStruct* self)
{
    if (self->unk30 == 0)
    {
        return -1;
    }

    SubStruct* sub = (SubStruct*)self->unk20;
    return (int32_t)sub->unk24;
}
}   // namespace ns_BGSPackageDataObjectList_GetAcquireType

// @f4 0x1406af430
namespace ns_BGSPackageDataObjectList_IsValidTarget {
struct Table {
    uint64_t value;
};
struct Owner {
    uint8_t pad00[0x20];
    Table table;   // 0x20
};
int Find_ObjectListItem(Table* table, void* key, void* hint, void* out);

bool BGSPackageDataObjectList_IsValidTarget(Owner* owner, void* b, void* c)
{
    uint64_t out;
    return Find_ObjectListItem(&owner->table, c, NULL, &out) != -1;
}
}   // namespace ns_BGSPackageDataObjectList_IsValidTarget

// @f4 0x1406af460
namespace ns_BGSPackageDataObjectList_GetHasFurtherTargets {
// BGSPackageDataObjectList_GetHasFurtherTargets: whether the 32-bit value at +0x30 is not zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BGSPackageDataObjectList_GetHasFurtherTargets();
};

bool Object::BGSPackageDataObjectList_GetHasFurtherTargets()
{
    return value != 0;
}
}   // namespace ns_BGSPackageDataObjectList_GetHasFurtherTargets

// @f4 0x1406af470
namespace ns_BGSPackageDataObjectList_AdvanceToNextTarget {
struct BGSPackageDataObjectList_AdvanceToNextTarget_Target
{
    uint8_t unk00[0x30];
    uint32_t flag_30;
};

extern "C" void BSTArray_ObjectListItem_BSTArrayHeapAllocator_Remove(BGSPackageDataObjectList_AdvanceToNextTarget_Target* rcx, uint32_t edx, uint32_t r8d);

extern "C" void BGSPackageDataObjectList_AdvanceToNextTarget(BGSPackageDataObjectList_AdvanceToNextTarget_Target* rcx)
{
    if (rcx->flag_30 != 0)
    {
        struct BGSPackageDataObjectList_AdvanceToNextTarget_RCX_Adjusted
        {
            uint8_t unk00[0x20];
            BGSPackageDataObjectList_AdvanceToNextTarget_Target target;
        };

        BGSPackageDataObjectList_AdvanceToNextTarget_RCX_Adjusted* rcx_adj = (BGSPackageDataObjectList_AdvanceToNextTarget_RCX_Adjusted*)rcx;
        BSTArray_ObjectListItem_BSTArrayHeapAllocator_Remove(&rcx_adj->target, 0, 1);
    }
}
}   // namespace ns_BGSPackageDataObjectList_AdvanceToNextTarget

// @f4 0x1406af490
namespace ns_BGSPackageDataObjectList_GetCount {
// The object behind the owner; only the virtual getter is modelled.
// src: reasoned name
class Base {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Get();  // vtable slot 0x50

    uint8_t m_pad08[8];
};

// The owner of the object.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x20];
    Base* m_object;     // +0x20
    uint8_t m_pad28[8];
    uint32_t m_count;   // +0x30
};

// Returns the object's value, or NULL when the owner has no entries.
// src: reasoned name
void* GetValue(Owner* self)
{
    if (self->m_count == 0)
        return 0;

    return self->m_object->Get();
}
}   // namespace ns_BGSPackageDataObjectList_GetCount

// @f4 0x1406af4b0
namespace ns_BGSPackageDataObjectList_IsEmpty {
// BGSPackageDataObjectList_IsEmpty: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BGSPackageDataObjectList_IsEmpty();
};

bool Object::BGSPackageDataObjectList_IsEmpty()
{
    return value == 0;
}
}   // namespace ns_BGSPackageDataObjectList_IsEmpty

// @f4 0x1406af4f0
namespace ns_BGSPackageDataObjectList_Clear {
// One stored element; its destructor is virtual and the object is 0x30 bytes.
// src: reasoned name
struct Element {
    virtual ~Element();
    char pad8[0x28];
};

// The array hangs off the owner at +0x20.
// src: reasoned name
struct Array {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

struct Owner {
    char pad0[0x20];
    Array array;  // +0x20
};

// Destroys every element and releases the array's block.
// src: reasoned name
void DestroyElements(Owner* self)
{
    Array* array = &self->array;
    Element* data = static_cast<Element*>(array->allocator.data);
    if (data != NULL) {
        uint32_t size = array->base.size;
        if (size != 0) {
            size_t count = size;
            do {
                data->~Element();
                ++data;
            } while (--count);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BGSPackageDataObjectList_Clear

// @f4 0x1406af550
namespace ns_BGSPackageDataObjectList_Randomize {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fAIDistanceRadiusMinLocation_uValue_str;

int BSRandom_Int_2(int minValue, int maxValue);

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual int unk30();

    void* field08;
    uint32_t field10;
    void* field18;
    uint32_t field20;
    uint32_t unk24;
    uint32_t field28;
    float unk2c;

    Object& operator=(const Object& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            field18 = other.field18;
            unk24 = other.unk24;
            (&unk2c)[0] = (&other.unk2c)[0];
            (&field20)[0] = (&other.field20)[0];
        }
        return *this;
    }

    void CopyFrom(const Object& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            field18 = other.field18;
            unk24 = other.unk24;
            (&field20)[0] = (&other.field20)[0];
            (&unk2c)[0] = (&other.unk2c)[0];
        }
    }

    void StoreFrom(const Object& other)
    {
        if (this != &other)
        {
            field10 = other.field10;
            (&unk2c)[0] = (&other.unk2c)[0];
            field18 = other.field18;
            unk24 = other.unk24;
            (&field20)[0] = (&other.field20)[0];
        }
    }
};

struct ObjectList
{
    void* unk00;
    void* field08;
    void* field10;
    void* field18;
    Object* entries;
    void* field28;
    uint32_t count;
};

void BGSPackageDataObjectList_Randomize(ObjectList* list)
{
    if (list->count <= 1)
        return;

    uint32_t first = 0;
    while (first < list->count)
    {
        if (list->entries[first].unk30() != 0)
            break;
        ++first;
    }

    Object temp;
    temp.field10 = BSUntypedPointerHandle_21_5_hNull;
    temp.field18 = 0;
    temp.field20 = 1;
    temp.unk24 = 0xffffffff;
    temp.unk2c = fAIDistanceRadiusMinLocation_uValue_str;

    for (uint32_t i = list->count - 1; i > first; --i)
    {
        uint32_t j = (uint32_t)BSRandom_Int_2((int)first, (int)i);
        if (i != j)
        {
            temp = list->entries[i];
            list->entries[i].CopyFrom(list->entries[j]);
            list->entries[j].StoreFrom(temp);
        }
    }
}
}   // namespace ns_BGSPackageDataObjectList_Randomize

// @f4 0x1406af6c0
namespace ns_BGSPackageDataObjectList_SaveGame {
struct SaveBuffer;

// Package data value; slot 7 writes it to a save buffer.
class PackageData
{
public:
    virtual ~PackageData();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void SaveGame(SaveBuffer* buffer);

    uint8_t valueData[0x20];
};

// One entry of the list: a key and its value object.
struct ObjectListEntry
{
    uint64_t key;
    PackageData data;  // 0x08
};

// BSTArray<ObjectListItem,BSTArrayHeapAllocator>.
struct ObjectListArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ObjectListEntry* items() const { return static_cast<ObjectListEntry*>(data); }
    uint32_t count() const { return size; }
};

// List-valued package data (BGSPackageDataObjectList).
struct PackageDataObjectList
{
    uint8_t headerData[0x18];
    ObjectListArray entries;  // 0x18

    void BGSPackageDataObjectList_SaveGame(SaveBuffer* buffer);
};

void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer* buffer, uint32_t count);
// Writes the entry count, then each entry's value.
void PackageDataObjectList::BGSPackageDataObjectList_SaveGame(SaveBuffer* buffer)
{
    const ObjectListArray* list = &entries;
    uint32_t count = list ? entries.count() : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    for (uint32_t i = 0; i < count; ++i)
        list->items()[i].data.SaveGame(buffer);
}
}   // namespace ns_BGSPackageDataObjectList_SaveGame

// @f4 0x1406af740
namespace ns_BGSPackageDataObjectList_LoadGame {
extern "C" uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" void BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0x18];
    void** unk18;
};

extern "C" void BGSPackageDataObjectList_LoadGame(Cls* self, void* arg)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(arg);
    BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize(&self->unk18, count);
    if (count != 0) {
        uint64_t n = count;
        uint64_t offset = 0;
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk18) + 8 + offset;
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[8])(p, arg);
            offset += 0x30;
            --n;
        } while (n != 0);
    }
}
}   // namespace ns_BGSPackageDataObjectList_LoadGame

// @f4 0x1406af7c0
namespace ns_BGSPackageDataObjectList_InitLoadGame {
// src: RTTI .?AVBGSPackageDataObjectList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataObjectList {
public:
    virtual void BGSPackageDataObjectList_InitItem();  // vtable slot 1
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataObjectList::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataObjectList_InitLoadGame

// @f4 0x1406af7d0
namespace ns_UnitTestBGSPackageDataObjectListFactory {
class TESObjectREFR;
struct BGSPackageDataList { char pad[0x20]; };
struct IPackageDataBase {
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Load(void* out, void* ctx);
	virtual void Finish(void* ctx);
};
struct IPackageDataTag {
	virtual void Slot0();
};
struct IPackageData : IPackageDataBase, IPackageDataTag {};
struct IPackageDataCreator {
	virtual void Slot0();
	virtual IPackageDataTag* Create();
};
struct FixedName {
	const void* p;
	bool operator==(const FixedName& o) const { return p == o.p; }
};
struct FactoryEntry {
	FixedName key;
	IPackageDataCreator* creator;
	FactoryEntry* next;
};
struct PackageFactoryManager {
	char pad0[0xc];
	unsigned int count;
	char pad1[4];
	FactoryEntry* sentinel;
	char pad2[0x1800];
	FactoryEntry* table;
};
struct PackageDataContext {
	TESObjectREFR* ref;
	void* data;
};

extern FixedName kPackageDataObjectListTypeName;
void BGSPackageDataList_ctor(void* list);
PackageFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
void BSCRC32_GenerateCRC_uint64(unsigned int* crc, const void* key, unsigned int init);
void BGSPackageDataList_DeleteData(void* list);
void BGSPackageDataList_dtor(void* list);

inline FactoryEntry* FindEntry(PackageFactoryManager& factory, const FixedName& key, unsigned int crc)
{
	FactoryEntry* entry = 0;
	if (factory.table) {
		entry = &factory.table[(factory.count - 1) & crc];
		if (entry && entry->next) {
			while (entry && !(entry->key == key)) {
				entry = entry->next;
				if (entry && entry == factory.sentinel)
					entry = 0;
			}
		} else
			entry = 0;
	}
	return entry;
}

// src: PC_PDB_2019 0x1406af7d0
void UnitTestBGSPackageDataObjectListFactory(TESObjectREFR& arRef)
{
	BGSPackageDataList list;
	PackageDataContext context;
	unsigned int crc;
	char out[8];
	BGSPackageDataList_ctor(&list);
	context.ref = &arRef;
	context.data = 0;
	PackageFactoryManager& factory = BSTSingletonImplicit_QInstance_IPackageData();
	BSCRC32_GenerateCRC_uint64(&crc, kPackageDataObjectListTypeName.p, 0);
	IPackageData* data = 0;
	FactoryEntry* entry = FindEntry(factory, kPackageDataObjectListTypeName, crc);
	if (entry && entry->creator) {
		IPackageDataTag* tag = entry->creator->Create();
		if (tag)
			data = static_cast<IPackageData*>(tag);
	}
	data->Load(&out, &context);
	data->Finish(&context);
	BGSPackageDataList_DeleteData(&list);
	BGSPackageDataList_dtor(&list);
}
}   // namespace ns_UnitTestBGSPackageDataObjectListFactory

// @f4 0x1406af8d0
namespace ns_BGSPackageDataObjectList_lambda_09a08ddd_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataObjectList_lambda_09a08ddd_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_09a08ddd_operator_call

// @f4 0x1406af950
namespace ns_BGSPackageDataObjectList_lambda_426b0707_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataObjectList_lambda_426b0707_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_426b0707_operator_call

// @f4 0x1406afa00
namespace ns_BGSPackageDataObjectList_lambda_69890d89_operator_call {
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

bool BGSPackageDataObjectList_lambda_69890d89_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_69890d89_operator_call

// @f4 0x1406afa50
namespace ns_BGSPackageDataObjectList_lambda_69890d89_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackageDataObjectList_lambda_69890d89_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSPackageDataObjectList_lambda_69890d89_helper_func_cdecl

// @f4 0x1406afad0
namespace ns_BGSPackageDataObjectList_lambda_aebb8c10_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPackageDataObjectList_lambda_aebb8c10_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_aebb8c10_operator_call

// @f4 0x1406afaf0
namespace ns_BGSPackageDataObjectList_lambda_aebb8c10_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPackageDataObjectList_lambda_aebb8c10_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_aebb8c10_helper_func_cdecl

// @f4 0x1406afb40
namespace ns_BGSPackageDataObjectList_lambda_50f0fde8_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_50f0fde8_operator_call

// @f4 0x1406afb80
namespace ns_BGSPackageDataObjectList_lambda_6a6cf6f3_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSPackageDataObjectList_lambda_6a6cf6f3_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_6a6cf6f3_operator_call

// @f4 0x1406afbc0
namespace ns_BGSPackageDataObjectList_lambda_83c66faa_operator_call {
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
int BGSPackageDataObjectList_lambda_83c66faa_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSPackageDataObjectList_lambda_83c66faa_operator_call

// @f4 0x1406afbf0
namespace ns_CompareArrays_ObjectListItem {
// ObjectListItem: 48 bytes // src: reasoned (from index calculation: ebx*48)
struct ObjectListItem {
    char _pad[0x30];
};

// BSTArray layout: pBuffer(0x00), capacity(0x08), pad(0x0C), iSize(0x10) // src: reasoned
struct BSTArray_ObjectListItem {
    ObjectListItem* pBuffer;
    uint32_t capacity;
    char _pad[4];
    uint32_t iSize;
};

// ObjectListItem::operator== // src: PDB 1.10.155
bool ObjectListItem_operator_eq(const ObjectListItem* a, const ObjectListItem* b);

// CompareArrays<ObjectListItem,ArrayEqualFunctor<...>,BSTArrayHeapAllocator,BSTArrayHeapAllocator> // src: PDB 1.10.155
bool CompareArrays_ObjectListItem(const BSTArray_ObjectListItem* arArray, const BSTArray_ObjectListItem* arOtherArray) {
    uint32_t iSize = arArray->iSize;
    bool result = false;
    if (arOtherArray->iSize == iSize) {
        result = true;
        for (uint32_t i = 0; i < iSize; i++) {
            if (!result) break;
            result = ObjectListItem_operator_eq(
                arArray->pBuffer + i,
                arOtherArray->pBuffer + i);
        }
    }
    return result;
}
}   // namespace ns_CompareArrays_ObjectListItem

// @f4 0x1406afc70
namespace ns_CompareArrays_ObjectListItem_BSTArrayHeapAllocator_BSTArrayHeapAllocator {
// Compares two arrays of package object-list items: equal when they have the same count and each pair of items at the
// same index compares equal (the comparison stops at the first difference).
// Names from the PDB (src: PDB 1.10.155): CompareArrays, ObjectListItem and its equality operator (in a comment),
// QBuffer. The array and the item are private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155 (size)
class ObjectListItem
{
public:
    bool ObjectListItem_operator_eq(const ObjectListItem& other) const;   // operator== (src: PDB 1.10.155)

    uint8_t unknown000[0x30];
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
    uint32_t QSize() const { return size; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& array, const BSTArray<T, OtherAllocator>& otherArray);

template <>
bool CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& array,
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& otherArray)
{
    uint32_t count = array.QSize();
    if (otherArray.QSize() == count)
    {
        bool same = true;
        for (uint32_t i = 0; i < count && same; ++i)
            same = array[i].ObjectListItem_operator_eq(otherArray[i]);
        return same;
    }
    return false;
}
}   // namespace ns_CompareArrays_ObjectListItem_BSTArrayHeapAllocator_BSTArrayHeapAllocator

// @f4 0x1406afcf0
namespace ns_BSTArray_ConstructItems_ObjectListItem {
// src: PC_PDB_2019 0x1406afcf0
// BSTArray<ObjectListItem,BSTArrayHeapAllocator>::ConstructItems<ObjectListItem const&>
// (Shared/AI/BGSPackageDataObjectList.cpp)

class TESBoundObject;

struct RefHandle {
    unsigned int iBits;
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

class ObjectListItem : public IAITarget {
public:
    RefHandle hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructItems<const ObjectListItem&>(unsigned int, unsigned int, const ObjectListItem&);
}   // namespace ns_BSTArray_ConstructItems_ObjectListItem

// @f4 0x1406afeb0
namespace ns_BSTArray_CopyTo_ObjectListItem {
class ObjectListItem
{
public:
    ObjectListItem& operator=(const ObjectListItem& arOther)
    {
        if (this != &arOther)
        {
            unk10 = arOther.unk10;
            unk18 = arOther.unk18;
            unk24 = arOther.unk24;
            unk20 = arOther.unk20;
            unk2C = arOther.unk2C;
        }
        return *this;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1406afeb0
template <>
template <>
bool BSTArray<ObjectListItem, BSTArrayHeapAllocator>::CopyTo<ObjectListItem, BSTArrayHeapAllocator>(BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ObjectListItem)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_ObjectListItem

// @f4 0x1406b0060
namespace ns_Find_ObjectListItem {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class Reference
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
};

struct ReferencePtr
{
    Reference* pointer;
};

struct HandleEntry
{
    char data[0x30];
};

struct HandleArray
{
    char* data;             // 0x00
    char pad08[8];
    uint32_t size;          // 0x10

    uint32_t Find_ObjectListItem(Reference* target, uint32_t start);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* handle, ReferencePtr* reference);

uint32_t HandleArray::Find_ObjectListItem(Reference* target, uint32_t start)
{
    uint32_t found = (uint32_t)-1;
    uint32_t count = size;
    for (uint32_t i = start; i < count && found == (uint32_t)-1; ++i)
    {
        ReferencePtr ref;
        ref.pointer = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&((HandleEntry*)(data + 0x10))[i], &ref);
        Reference* r = ref.pointer;
        bool same = r == target;
        if (r)
        {
            HandleRefObject* h = &r->handleRef;
            if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
                h->DeleteThis();
        }
        if (same)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_ObjectListItem

// @f4 0x1406b0120
namespace ns_FindFirstGreaterEqualSorted_ObjectListItem {
void FindFirstGreaterEqualSorted_ObjectListItem_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_ObjectListItem_ArrayQuickSortFunctor(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_ObjectListItem_bool(apA, apB, apC, acBuffer);
}
}   // namespace ns_FindFirstGreaterEqualSorted_ObjectListItem

// @f4 0x1406b0230
namespace ns_IsInArray_ObjectListItem {
int Find_ObjectListItem(void* self, void* arg0, int arg1, void* arg2);

bool IsInArray_ObjectListItem(void* self, void* arg0, void* arg2)
{
    return Find_ObjectListItem(self, arg0, 0, arg2) != -1;
}
}   // namespace ns_IsInArray_ObjectListItem

// @f4 0x1406b0250
namespace ns_SortedInsert_ObjectListItem {
extern "C" int32_t FindFirstGreaterEqualSorted_ObjectListItem_bool(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_ObjectListItem(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_ObjectListItem_bool(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace ns_SortedInsert_ObjectListItem

// @f4 0x1406b02a0
namespace ns_SortedInsert_ObjectListItem_BSTArrayHeapAllocator {
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class TESBoundObject;

class ObjectListItem : public IAITarget
{
public:
    unsigned int hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;

    bool operator>(const ObjectListItem& arThat) const
    {
        return uiAcquireType == arThat.uiAcquireType
            ? !(fSortDist <= arThat.fSortDist)
            : uiAcquireType > arThat.uiAcquireType;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

extern bool BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert(void* self, unsigned int aiIndex, ObjectListItem const& aValue);

template<class T, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue);

template<>
// src: PC_PDB_2019 0x1406b02a0
unsigned int SortedInsert(BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arArray, const ObjectListItem& arValue)
{
    unsigned int index = -1;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && index == -1) {
            unsigned int mid = low + ((high - low) >> 1);
            const ObjectListItem& item = static_cast<ObjectListItem*>(arArray.data)[mid];
            if (!(arValue > item)) {
                if (item > arValue)
                    high = mid - 1;
                else
                    index = mid;
            } else {
                low = mid + 1;
            }
        }
        if (index == -1)
            index = low;
    }
    if (index != -1)
        BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert(&arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_ObjectListItem_BSTArrayHeapAllocator

// @f4 0x1406b0370
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataObjectList {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataObjectList;
// vtable of AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataObjectList;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataObjectList;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataObjectList;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataObjectList

// @f4 0x1406b03c0
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataObjectList {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataObjectList;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataObjectList(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataObjectList;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataObjectList

// @f4 0x1406b0410
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ObjectListItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_ctor

// @f4 0x1406b05b0
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_dtor {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_ObjectListItem_BSTArrayHeapAllocator_dtor(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 6;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_dtor

// @f4 0x1406b0630
namespace ns_BGSPackageDataObjectList_dtor {
uint64_t BSTArray_ObjectListItem_BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char BGSPackageDataObjectList_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSPackageDataObjectList_vftable_IPackageData[];
extern unsigned char BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern unsigned char IPackageData_vftable[];
extern unsigned char IAIWorldLocationHandle_vftable[];

uint64_t BGSPackageDataObjectList_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x20) = reinterpret_cast<uintptr_t>(BGSPackageDataObjectList_vftable_IAIWorldLocationHandle);
    *reinterpret_cast<uint64_t*>((arg1 + 0x20) - 0x18) = reinterpret_cast<uintptr_t>(BGSPackageDataObjectList_vftable_IPackageData);
    BSTArray_ObjectListItem_BSTArrayHeapAllocator_dtor((arg1 + 0x20));
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IAITarget_vftable_IPackageData);
    BSFixedString_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(IPackageData_vftable);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
    return reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
}
}   // namespace ns_BGSPackageDataObjectList_dtor

// @f4 0x1406b0750
namespace ns_ObjectListValidTargetFunctor_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class Reference
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
};

struct ReferencePtr
{
    Reference* pointer;
};

struct Holder
{
    char pad00[0x10];
    char handle[0x10];                  // 0x10
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* handle, ReferencePtr* reference);

struct Owner
{
    bool ObjectListValidTargetFunctor_operator_call(Holder* holder, Reference* target);
};

bool Owner::ObjectListValidTargetFunctor_operator_call(Holder* holder, Reference* target)
{
    ReferencePtr ref;
    ref.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(holder->handle, &ref);
    Reference* r = ref.pointer;
    bool same = r == target;
    if (r)
    {
        HandleRefObject* h = &r->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
    return same;
}
}   // namespace ns_ObjectListValidTargetFunctor_operator_call

// @f4 0x1406b07c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataObjectList {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataObjectList, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataObjectList

// @f4 0x1406b0810
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataObjectList {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataObjectList, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataObjectList

// @f4 0x1406b0860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataObjectList {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataObjectList, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataObjectList_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataObjectList

// @f4 0x1406b08b0
namespace ns_BGSPackageDataObjectList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataObjectList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataObjectList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPackageDataObjectList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataObjectList_scalar_deleting_dtor

// @f4 0x1406b0910
namespace ns_ObjectListItem_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    int m28; // +0x28
    float m2c; // +0x2c
};

extern float fAIDistanceRadiusMinLocation_uValue_str;
extern int MemoryManager_Instance_uiinitFence;
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char IPackageData_vftable[];
extern unsigned char IAIWorldLocationHandle_vftable[];
extern unsigned char ObjectListItem_vftable_IAIWorldLocationHandle[];
extern unsigned char ObjectListItem_vftable_IPackageData[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ObjectListItem_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = ObjectListItem_vftable_IAIWorldLocationHandle;
    apArg1->m8 = ObjectListItem_vftable_IPackageData;
    (&apArg1->m10)[0] = BSUntypedPointerHandle_21_5_hNull;
    apArg1->m24 = 0xffffffff;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m2c = fAIDistanceRadiusMinLocation_uValue_str;
    apArg1->m8 = IPackageData_vftable;
    apArg1->m0 = IAIWorldLocationHandle_vftable;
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
}   // namespace ns_ObjectListItem_scalar_deleting_dtor

// @f4 0x1406b09b0
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Add {
class TESObjectREFR;
class TESBoundObject;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (name)
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle hHandle;
};

// The AI world-location interface.  src: RTTI (vtable ??_7IAIWorldLocationHandle@@6B@)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

// The package-data interface.  src: RTTI (vtable ??_7IAITarget@@6BIPackageData@@@)
class IPackageData {
public:
    virtual ~IPackageData();
};

// A package target: both interfaces.  src: RTTI (vtables ??_7IAITarget@@6BIAIWorldLocationHandle@@@ / 6BIPackageData@@@)
class IAITarget : public IAIWorldLocationHandle, public IPackageData {
};

// One entry of a package's object list, kept sorted by acquire type, then by distance.  src: PC_PDB_2019 (layout)
class ObjectListItem : public IAITarget {
public:
    // Orders by acquire type, then by sort distance.
    bool operator>(const ObjectListItem& arRHS) const {
        return uiAcquireType == arRHS.uiAcquireType ? fSortDist > arRHS.fSortDist : uiAcquireType > arRHS.uiAcquireType;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 10
    TESBoundObject* pObject;                                                // 18
    int iAmount;                                                            // 20
    unsigned int uiAcquireType;                                             // 24
    float fSortDist;                                                        // 28
    float fRadius;                                                          // 2C
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue);

private:
    // Copy-constructs uiCount items from aP0, starting at uiStart (the out-of-line ObjectListItem copy at 0x1406afcf0
    // compiles byte-exact from this loop).  src: PC_PDB_2019 (BSTArray::ConstructItems<P0>)
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends a copy of aValue, growing the buffer through the allocator functor; returns the new element's index, or -1
// when the buffer could not grow. The capacity is read before the functor is built (as an inline accessor evaluated
// first would); that read's temporary is what gives the game's register choice for the new element's address.
// src: PC_PDB_2019 0x1406b09b0
template <>
unsigned int BSTArray<ObjectListItem, BSTArrayHeapAllocator>::Add(const ObjectListItem& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(ObjectListItem));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const ObjectListItem&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Add

// @f4 0x1406b0a50
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_AddUninitialized {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406b0a90
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Clear {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_ObjectListItem_BSTArrayHeapAllocator_Clear(Array* self, uint8_t deallocate)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void** vtable = p->vtable;
                typedef void (*Dtor)(void*, void*);
                Dtor dtor = reinterpret_cast<Dtor>(vtable[0]);
                dtor(p, nullptr);
                p = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(p) + 0x30);
            }
        }
        if (deallocate != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Clear

// @f4 0x1406b0b00
namespace ns_ObjectListItem_Compare {
// Always true (a trivial override).
bool ObjectListItem_Compare()
{
    return true;
}
}   // namespace ns_ObjectListItem_Compare

// @f4 0x1406b0b10
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_ConstructDefaultItems {
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class TESForm;
class ObjectRefHandle {
    unsigned value;
public:
    ObjectRefHandle(const ObjectRefHandle& other) : value(other.value) {}
};
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern const float fAIDistanceRadiusMinLocation_uValue_str;

class ObjectListItem : public IAITarget {
    ObjectRefHandle handle;
    TESForm* form;
    unsigned count;
    int index;
    unsigned flags;
    float percent;
public:
    virtual ~ObjectListItem();
    ObjectListItem()
        : handle(BSUntypedPointerHandle_21_5_hNull), form(0), count(1), index(-1), flags(0), percent(fAIDistanceRadiusMinLocation_uValue_str) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1406b0b10
void BSTArray<ObjectListItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectListItem* next = static_cast<ObjectListItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectListItem;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1406b0b80
namespace ns_ObjectListItem_Copy {
// Does nothing (an empty override or callback).
void ObjectListItem_Copy()
{
}
}   // namespace ns_ObjectListItem_Copy

// @f4 0x1406b0b90
namespace ns_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Create {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t type, uint32_t a, uint32_t b);
extern "C" void* BGSPackageDataObjectList_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (p != nullptr) {
        void* q = BGSPackageDataObjectList_ctor(p);
        if (q != nullptr) {
            return static_cast<uint8_t*>(q) + 8;
        }
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Create

// @f4 0x1406b0bf0
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataObjectList_IPackageData_Destroy
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b0c10
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_DestructItems {
struct Element48
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementOwner
{
    Element48* elements;
};

void BSTArray_ObjectListItem_BSTArrayHeapAllocator_DestructItems(ElementOwner* owner, uint32_t index, uint32_t count)
{
    Element48* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x1406b0c50
namespace ns_ObjectListItem_GetDescription {
// Does nothing (an empty override or callback).
void ObjectListItem_GetDescription()
{
}
}   // namespace ns_ObjectListItem_GetDescription

// @f4 0x1406b0c60
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_GetFirst {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArray_ObjectListItem_BSTArrayHeapAllocator_GetFirst(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_GetFirst

// @f4 0x1406b0c70
namespace ns_BGSPackageDataObjectList_GetIterInterface {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSPackageDataObjectList_GetIterInterface(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BGSPackageDataObjectList_GetIterInterface

// @f4 0x1406b0c80
namespace ns_ObjectListItem_InitItem {
// Does nothing (an empty override or callback).
void ObjectListItem_InitItem()
{
}
}   // namespace ns_ObjectListItem_InitItem

// @f4 0x1406b0c90
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert {
struct IAIWorldLocationHandle
{
    virtual void v0();
};

struct IPackageData
{
    virtual void p0();
};

struct ObjectListItem : public IAIWorldLocationHandle, public IPackageData
{
    ObjectListItem(const ObjectListItem& other)
        : f10(other.f10), f18(other.f18), f20(other.f20), f24(other.f24), f28(other.f28), f2c(other.f2c) {}

    uint32_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
};

struct ObjectList : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert(ObjectList* array, uint32_t index, const ObjectListItem* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, cap, index, sizeof(ObjectListItem));
    if (ok) {
        ObjectListItem* slot = (ObjectListItem*)array->data + index;
        if (slot)
            new (slot) ObjectListItem(*item);
    }
    return ok;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Insert

// @f4 0x1406b0d40
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ObjectListItem_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_ObjectListItem_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 48);
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1406b0d80
namespace ns_ObjectListItem_Load {
// Does nothing (an empty override or callback).
void ObjectListItem_Load()
{
}
}   // namespace ns_ObjectListItem_Load

// @f4 0x1406b0d90
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_MoveItems {
struct ObjectListItem;  // ObjectListItem

// BSTArray<ObjectListItem, BSTArrayHeapAllocator>
struct ObjectListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObjectListItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(ObjectListItem) */);
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_MoveItems

// @f4 0x1406b0dd0
namespace ns_BGSPackageDataObjectList_QType {
class BSFixedString;
extern const BSFixedString kPackageDataObjectListTypeName;

class BGSPackageDataObjectList {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataObjectList::GetTypeName() const
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataObjectList_QType

// @f4 0x1406b0de0
namespace ns_AIWorldLocationContext_QUser {
// An object that hands out the pointer it holds.  src: reasoned from the field read
struct Holder
{
    void* value;   // 00
};

void* AIWorldLocationContext_QUser(Holder* holder)
{
    return holder->value;
}
}   // namespace ns_AIWorldLocationContext_QUser

// @f4 0x1406b0df0
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Remove {
struct Item {
    virtual void Destroy(bool free);
    uint8_t unk08[0x28];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_ObjectListItem_BSTArrayHeapAllocator_Remove(Arr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item* it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    it->Destroy(false);
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            it->Destroy(false);
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item));
    arr->base.size -= count;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_Remove

// @f4 0x1406b0ec0
namespace ns_ObjectListItem_Save {
// Does nothing (an empty override or callback).
void ObjectListItem_Save()
{
}
}   // namespace ns_ObjectListItem_Save

// @f4 0x1406b0ed0
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1406b0f10
namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ObjectListItem_BSTArrayHeapAllocator_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_ObjectListItem_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x28];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1406b0f10
    bool BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ObjectListItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_ObjectListItem_BSTArrayHeapAllocator_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ObjectListItem_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_ObjectListItem_BSTArrayHeapAllocator_SetSize

// @f4 0x142a569d0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList

// @f4 0x142a569f0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList

// @f4 0x142a56a10
namespace ns_init_DEG_15_BGSPackageDataObjectList {
extern float DEG_1_BGSPackageDataObjectList;
extern float real_41700000;
extern float DEG_15_BGSPackageDataObjectList;

void init_DEG_15_BGSPackageDataObjectList()
{
	DEG_15_BGSPackageDataObjectList = real_41700000 * DEG_1_BGSPackageDataObjectList;
}
}   // namespace ns_init_DEG_15_BGSPackageDataObjectList

// @f4 0x142a56a30
namespace ns_init_DEG_1_BGSPackageDataObjectList {
extern float DEG_TO_RAD_BGSPackageDataObjectList;
extern float DEG_1_BGSPackageDataObjectList;

void init_DEG_1_BGSPackageDataObjectList()
{
    DEG_1_BGSPackageDataObjectList = DEG_TO_RAD_BGSPackageDataObjectList;
}
}   // namespace ns_init_DEG_1_BGSPackageDataObjectList

// @f4 0x142a56a50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageDataObjectList {
extern unsigned char EmptyIdentifierSC_BGSPackageDataObjectList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageDataObjectList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackageDataObjectList, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageDataObjectList

// @f4 0x142a56a60
namespace ns_init_autoRegBGSPackageDataObjectList {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* autoRegBGSPackageDataObjectList;
    extern uint64_t kPackageDataObjectListTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataObjectList[];
    void atexit_autoRegBGSPackageDataObjectList();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56a60
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataObjectList;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataObjectListTypeName, creator);
        autoRegBGSPackageDataObjectList = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataObjectList));
    }
    return atexit(atexit_autoRegBGSPackageDataObjectList);
}
}   // namespace ns_init_autoRegBGSPackageDataObjectList

// @f4 0x142a56b30
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataObjectList {
extern float DEG_15_BGSPackageDataObjectList;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataObjectList;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataObjectList()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataObjectList = DEG_15_BGSPackageDataObjectList;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageDataObjectList

// @f4 0x142a56b50
namespace ns_init_kPackageDataObjectListTypeName {
class BSFixedString;

extern BSFixedString kPackageDataObjectListTypeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataObjectListTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataObjectListTypeName()
{
    BSFixedString_ctor_char(&kPackageDataObjectListTypeName, "ObjectList");
    atexit_atonexit(atexit_kPackageDataObjectListTypeName);
}
}   // namespace ns_init_kPackageDataObjectListTypeName

// @f4 0x142bb85f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageDataObjectList {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageDataObjectList

// @f4 0x142bb8690
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList

// @f4 0x142bb86a0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageDataObjectList

// @f4 0x142bb86b0
namespace ns_atexit_autoRegBGSPackageDataObjectList {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataObjectList;

void atexit_autoRegBGSPackageDataObjectList()
{
    autoRegBGSPackageDataObjectList = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataObjectList

// @f4 0x142bb86c0
namespace ns_atexit_kPackageDataObjectListTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataObjectListTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataObjectListTypeName() { BSFixedString_dtor(&kPackageDataObjectListTypeName); }
}   // namespace ns_atexit_kPackageDataObjectListTypeName
